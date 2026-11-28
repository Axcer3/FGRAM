#include "services/PostManager.h"

#include <algorithm>

#include "models/EventPost.h"
#include "models/LostFoundPost.h"
#include "core/TextUtil.h"
#include "models/PollPost.h"
#include "services/DeletePostAction.h"
#include "services/PostFactory.h"
#include "services/Services.h"

Post* PostManager::find(int id) const { return s_.postRepo().find(id); }

void PostManager::save() {
    s_.postRepo().markChanged();   // saveChanged() also rebuilds tags.txt
    s_.saveChanged();
}

void PostManager::afterPublish(Post& post) {
    Account* author = s_.users().byId(post.authorId());
    if (author) {
        author->recordPost(Time::now());
        s_.users().save();
    }
    for (const auto& name : post.mentions()) {
        Account* m = s_.users().byUsername(name);
        if (m && m->id() != post.authorId())
            s_.events().publish(Event::interaction(EventType::Mentioned, post.authorId(), m->id(), post.id(),
                                                   "mentioned @" + m->username() + " in post #" + std::to_string(post.id())));
    }
    if (post.kind() == PostKind::Notice)   // X2: pinned in every feed and one notification for everyone
        s_.events().publish(Event::interaction(EventType::NoticePublished, post.authorId(), 0, post.id(),
                                               "published notice #" + std::to_string(post.id()), false,
                                               TextUtil::truncate(post.caption(), 50)));
}

Result PostManager::create(const PostDraft& draft, Post** created) {
    std::string error;
    std::unique_ptr<Post> post = PostFactory::create(draft, error);
    if (!post) return Result::failure(error);
    Post* p = publish(std::move(post));
    if (created) *created = p;
    if (!p) return Result::failure("You cannot share this kind of post.");
    return Result::success(p->draft() ? "Saved as a draft." : (p->isPublished(Time::now()) ? "Posted!" : "Scheduled."));
}

Post* PostManager::publish(std::unique_ptr<Post> post) {
    if (!post || !s_.users().byId(post->authorId())) return nullptr;
    Account* author = s_.users().byId(post->authorId());
    if ((post->kind() == PostKind::Notice && !author->canPostNotices()) ||
        (post->kind() == PostKind::Event && !author->canCreateEvents()))
        return nullptr;  // only faculty and societies may post notices and events
    Post* raw = s_.postRepo().add(std::move(post));
    Time now = Time::now();
    std::string what = raw->draft() ? "saved a draft" : (raw->isPublished(now) ? "posted" : "scheduled");
    if (raw->isPublished(now)) afterPublish(*raw);
    s_.events().activity(raw->authorId(), what + " " + raw->kindName() + " #" + std::to_string(raw->id()));
    save();
    return raw;
}

Result PostManager::edit(int postId, int userId, const std::string& caption) {
    Post* p = find(postId);
    if (!p) return Result::failure("Post not found.");
    Account* editor = s_.users().byId(userId);
    if (!editor || !editor->canEditPost(p->authorId())) return Result::failure("You can only edit your own posts.");
    if (caption.size() > 2000) return Result::failure("That caption is too long.");
    p->edit(caption);
    s_.events().activity(userId, "edited post #" + std::to_string(postId));
    save();
    return Result::success("Post updated.");
}

void PostManager::purge(int postId) {
    s_.comments().removeForPost(postId);
    s_.notifications().removeForPost(postId);
    s_.collections().removePost(postId);   // saved entries go once the delete can no longer be undone
    s_.postRepo().remove(postId);
}

Result PostManager::remove(int postId, int userId) {
    return s_.history().perform(std::make_unique<DeletePostAction>(postId, userId));
}

bool PostManager::toggleLike(int postId, int userId) {
    Post* p = find(postId);
    if (!p || !s_.feed().canView(*p, userId)) return false;
    bool liked = p->toggleLike(userId);
    save();
    s_.events().publish(Event::interaction(liked ? EventType::Liked : EventType::Unliked, userId, p->authorId(), postId,
                                           (liked ? "liked post #" : "unliked post #") + std::to_string(postId)));
    return liked;
}

Result PostManager::vote(int postId, int userId, int option) {
    auto* poll = dynamic_cast<PollPost*>(find(postId));
    if (!poll || !s_.feed().canView(*poll, userId)) return Result::failure("Poll not found.");
    if (!poll->vote(userId, option)) return Result::failure("Pick one of the options.");
    s_.events().activity(userId, "voted in poll #" + std::to_string(postId));
    save();
    return Result::success("Vote saved.");
}

Result PostManager::rsvp(int postId, int userId, Rsvp choice) {
    auto* ev = dynamic_cast<EventPost*>(find(postId));   // the action itself only exists for events
    if (!ev || !s_.feed().canView(*ev, userId)) return Result::failure("Event not found.");
    Rsvp now = ev->answer(userId, choice);   // the post validates: one answer per person
    save();
    s_.events().activity(userId, "answered event #" + std::to_string(postId));
    switch (now) {
        case Rsvp::Going: return Result::success("You are going!");
        case Rsvp::Maybe: return Result::success("Marked as maybe.");
        case Rsvp::CantGo: return Result::success("Marked as can't go.");
        case Rsvp::None: break;
    }
    return Result::success("Answer removed.");
}

Result PostManager::toggleSave(int postId, int userId, const std::string& collection) {
    Post* p = find(postId);
    if (!p || !s_.feed().canView(*p, userId)) return Result::failure("Post not found.");
    return s_.collections().toggleSave(userId, postId, collection);
}

Result PostManager::setArchived(int postId, int userId, bool on) {
    Post* p = find(postId);
    if (!p || p->authorId() != userId) return Result::failure("Post not found.");
    p->setArchived(on);
    if (on) p->setPinned(false);
    s_.events().activity(userId, std::string(on ? "archived" : "unarchived") + " post #" + std::to_string(postId));
    save();
    return Result::success(on ? "Archived - only you can see it." : "Back on your profile.");
}

Result PostManager::setPinned(int postId, int userId, bool on) {
    Post* p = find(postId);
    if (!p || p->authorId() != userId) return Result::failure("Post not found.");
    if (on) {
        int pinned = 0;
        for (const auto& x : s_.postRepo().items())
            if (x->authorId() == userId && x->pinned()) ++pinned;
        if (pinned >= 3) return Result::failure("You can pin up to 3 posts.");
    }
    p->setPinned(on);
    save();
    return Result::success(on ? "Pinned to your profile." : "Unpinned.");
}

Result PostManager::claim(int postId, int userId) {
    auto* lf = dynamic_cast<LostFoundPost*>(find(postId));
    if (!lf) return Result::failure("Post not found.");
    if (lf->authorId() != userId) return Result::failure("Only the person who posted this can mark it as claimed.");
    if (lf->isClaimed()) return Result::failure("This item is already claimed.");
    lf->claim(userId);
    s_.events().publish(Event::lostFoundClaimed(userId, postId));
    save();
    return Result::success("Marked as claimed.");
}

Result PostManager::publishDraft(int postId, int userId) {
    Post* p = find(postId);
    if (!p || p->authorId() != userId) return Result::failure("Post not found.");
    if (!p->draft()) return Result::failure("This post is already published.");
    p->setDraft(false);
    Time now = Time::now();
    if (p->isPublished(now)) {
        p->setCreatedAt(now);
        afterPublish(*p);
    }
    s_.events().activity(userId, "published draft #" + std::to_string(postId));
    save();
    return Result::success(p->isPublished(now) ? "Published." : "Scheduled.");
}

Result PostManager::report(int postId, int userId, const std::string& reason) {
    Post* p = find(postId);
    if (!p) return Result::failure("Post not found.");
    if (p->authorId() == userId) return Result::failure("You cannot report your own post.");
    return s_.reports().report(userId, "post", postId, reason);
}

void PostManager::publishDue() {
    Time now = Time::now();
    bool changed = false;
    for (const auto& p : s_.postRepo().items()) {
        if (p->draft() || !p->scheduledAt().isSet() || p->scheduledAt() > now) continue;
        p->setCreatedAt(p->scheduledAt());
        p->setScheduledAt(Time());
        afterPublish(*p);
        s_.events().activity(p->authorId(), "scheduled post #" + std::to_string(p->id()) + " went live");
        changed = true;
    }
    if (changed) save();
}

int PostManager::publishedCount(int authorId) const {
    Time now = Time::now();
    int n = 0;
    for (const auto& p : s_.postRepo().items())
        if (p->authorId() == authorId && p->isPublished(now) && !p->archived()) ++n;
    return n;
}

int PostManager::totalLikes(int authorId) const {
    int n = 0;
    for (const auto& p : s_.postRepo().items())
        if (p->authorId() == authorId) n += p->likeCount();
    return n;
}

void PostManager::removeAllFor(int userId) {
    std::vector<int> mine;
    std::vector<std::string> images;
    for (const auto& p : s_.postRepo().items())
        if (p->authorId() == userId) {
            mine.push_back(p->id());
            for (const auto& img : p->images()) images.push_back(img);
        }
    for (int id : mine) purge(id);
    for (const auto& p : s_.postRepo().items()) p->forgetUser(userId);   // likes, votes, RSVPs: each kind knows its own
    s_.removeUnusedImages(images);
    save();
}
