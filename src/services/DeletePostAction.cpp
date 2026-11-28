#include "services/DeletePostAction.h"

#include "services/Services.h"

Result DeletePostAction::run(Services& s) {
    Post* p = s.posts().find(postId_);
    if (!p) return Result::failure("Post not found.");
    Account* deleter = s.users().byId(actorId());
    // P5: the permission is asked of the account (an Admin may delete anyone's post).
    if (!deleter || !deleter->canDeletePost(p->authorId())) return Result::failure("You can only delete your own posts.");
    int author = p->authorId();
    post_ = s.postRepo().take(postId_);
    comments_ = s.comments().extractForPost(postId_);
    s.notifications().removeForPost(postId_);
    if (author != actorId())
        s.events().publish(Event::moderation(actorId(), "removed post #" + std::to_string(postId_) + " by " +
                                                            s.users().handleOf(author), postId_));
    s.events().activity(actorId(), "deleted post #" + std::to_string(postId_));
    s.posts().save();
    s.comments().save();
    return Result::success("Post deleted.");
}

Result DeletePostAction::undo(Services& s) {
    if (!post_) return Result::failure("Nothing to undo.");
    s.postRepo().add(std::move(post_));
    s.comments().restore(std::move(comments_));
    s.events().activity(actorId(), "restored post #" + std::to_string(postId_));
    s.posts().save();
    s.comments().save();
    return Result::success("Post restored.");
}

void DeletePostAction::commit(Services& s) {
    if (!post_) return;
    std::vector<std::string> images = post_->images();
    s.collections().removePost(postId_);
    s.messages().removeSharesOf(postId_);
    post_.reset();       // the destructors free the post and its comments
    comments_.clear();
    s.removeUnusedImages(images);
}
