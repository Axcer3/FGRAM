#include "services/FeedService.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "services/Services.h"

void FeedService::sortPosts(std::vector<Post*>& posts, const FeedOrder& order) {
    std::stable_sort(posts.begin(), posts.end(), [&order](const Post* a, const Post* b) { return order(a, b); });
}

bool FeedService::canViewProfile(const Account& owner, int viewerId) const {
    return owner.contentVisibleTo(viewerId, s_.follows());
}

bool FeedService::canView(const Post& post, int viewerId) const {
    if (post.authorId() == viewerId) return true;
    Time now = Time::now();
    if (!post.isPublished(now) || post.archived()) return false;
    if (!post.visibleTo(viewerId, now)) return false;
    Account* author = s_.users().byId(post.authorId());
    return author && canViewProfile(*author, viewerId);
}

bool FeedService::listable(const Post& post, int viewerId, const Time& now) const {
    return post.isPublished(now) && !post.archived() && canView(post, viewerId);
}

std::vector<Post*> FeedService::home(int viewerId, const FeedOrder& order) const {
    Time now = Time::now();
    Post* notice = pinnedNotice(viewerId);
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (p.get() == notice || !listable(*p, viewerId, now)) continue;
        Account* author = s_.users().byId(p->authorId());
        if (!author || !author->feedShows(viewerId, s_.follows())) continue;   // block, private, mute
        int a = p->authorId();
        bool wanted = a == viewerId || s_.follows().isFollowing(viewerId, a) || p->kind() == PostKind::Notice;
        if (wanted && order.keeps(*p, viewerId, s_.follows())) out.push_back(p.get());
    }
    sortPosts(out, order);
    return out;
}

Post* FeedService::pinnedNotice(int viewerId) const {
    std::vector<Post*> notices = board(PostKind::Notice, viewerId);
    return notices.empty() ? nullptr : notices.front();
}

std::vector<Post*> FeedService::explore(int viewerId) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (p->authorId() == viewerId || !listable(*p, viewerId, now)) continue;
        Account* author = s_.users().byId(p->authorId());
        if (!author || author->isPrivate() || !author->feedShows(viewerId, s_.follows())) continue;   // public posts only
        out.push_back(p.get());
    }
    sortPosts(out, MostLikedOrder());
    return out;
}


std::vector<Post*> FeedService::profile(int ownerId, int viewerId) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (p->authorId() != ownerId) continue;
        if (ownerId == viewerId ? (!p->isPublished(now) || p->archived()) : !listable(*p, viewerId, now)) continue;
        out.push_back(p.get());
    }
    std::stable_sort(out.begin(), out.end(), [](const Post* a, const Post* b) {
        if (a->pinned() != b->pinned()) return a->pinned();
        return NewestFirstOrder()(a, b);
    });
    return out;
}

std::vector<Post*> FeedService::archived(int ownerId) const {
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items())
        if (p->authorId() == ownerId && p->archived() && !p->draft()) out.push_back(p.get());
    sortPosts(out, NewestFirstOrder());
    return out;
}

std::vector<Post*> FeedService::drafts(int ownerId) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items())
        if (p->authorId() == ownerId && !p->isPublished(now)) out.push_back(p.get());
    sortPosts(out, NewestFirstOrder());
    return out;
}

std::vector<Post*> FeedService::saved(int userId) const {
    std::vector<Post*> out;
    for (int id : s_.collections().savedPosts(userId)) {
        Post* p = s_.postRepo().find(id);
        if (p && canView(*p, userId) && !p->archived()) out.push_back(p);
    }
    return out;
}

std::vector<Post*> FeedService::board(PostKind kind, int viewerId) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items())
        if (p->kind() == kind && listable(*p, viewerId, now)) out.push_back(p.get());
    sortPosts(out, BoardOrder(now));
    return out;
}

Post* FeedService::nextEvent(int authorId, int viewerId) const {
    Time now = Time::now();
    Post* best = nullptr;
    for (Post* p : profile(authorId, viewerId)) {
        Time when = p->happensAt();
        if (!when.isSet() || when < now) continue;
        if (!best || when < best->happensAt()) best = p;
    }
    return best;
}

Profile FeedService::profileOf(const Account& owner, int viewerId) const {
    std::vector<const Post*> posts;
    for (Post* p : profile(owner.id(), viewerId)) posts.push_back(p);
    return Profile(owner, posts, s_.follows().followerCount(owner.id()), s_.follows().followingCount(owner.id()));
}

std::vector<Post*> FeedService::noticesAndEvents(int ownerId, int viewerId) const {
    std::vector<Post*> out;
    for (Post* p : profile(ownerId, viewerId))
        if (p->kind() == PostKind::Notice || p->kind() == PostKind::Event) out.push_back(p);
    return out;
}
