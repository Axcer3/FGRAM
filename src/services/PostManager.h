#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Result.h"
#include "core/Time.h"
#include "models/Comment.h"
#include "models/Post.h"
#include "models/Rsvp.h"
#include "services/AccountDataOwner.h"
#include "services/PostDraft.h"

class Services;

// Everything that changes a post: publish, edit, delete (with undo), like, vote,
// save, archive, pin, drafts and scheduled posts.
class PostManager : public AccountDataOwner {
public:
    explicit PostManager(Services& s) : s_(s) {}

    Post* publish(std::unique_ptr<Post> post);   // saved as published, draft or scheduled
    // C1: builds the post through PostFactory and publishes it. The Result says why it failed.
    Result create(const PostDraft& draft, Post** created = nullptr);
    Post* find(int id) const;

    Result edit(int postId, int userId, const std::string& caption);
    Result remove(int postId, int userId);       // a DeletePostAction: undoable for five seconds (I7)

    bool toggleLike(int postId, int userId);
    Result vote(int postId, int userId, int option);
    Result rsvp(int postId, int userId, Rsvp choice);   // X3: going / maybe / can't go
    Result toggleSave(int postId, int userId, const std::string& collection = "");
    Result setArchived(int postId, int userId, bool on);
    Result setPinned(int postId, int userId, bool on);   // at most three pinned posts
    Result claim(int postId, int userId);                // lost & found: Open -> Claimed (original poster only)
    Result publishDraft(int postId, int userId);
    Result report(int postId, int userId, const std::string& reason);

    void publishDue();                           // scheduled posts whose time has come
    int publishedCount(int authorId) const;
    int totalLikes(int authorId) const;
    void removeAllFor(int userId) override;               // used when an account is deleted
    void save();

private:
    void afterPublish(Post& post);               // streaks, mention notices, tag index
    void purge(int postId);                      // permanent removal with every dependent record

    Services& s_;
};
