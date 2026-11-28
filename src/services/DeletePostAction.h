#pragma once
#include <memory>
#include <vector>

#include "models/Comment.h"
#include "models/Post.h"
#include "services/UndoableAction.h"

// I7 / P5: deleting a post. The post and its comments are taken out of the files and kept
// here; undo() puts them back, commit() finishes the delete once five seconds have passed
// (saved entries, shared copies in chats and unused picture files go too).
class DeletePostAction : public UndoableAction {
public:
    DeletePostAction(int postId, int userId) : UndoableAction(userId), postId_(postId) {}

    Result run(Services& s) override;
    Result undo(Services& s) override;
    void commit(Services& s) override;
    std::string undoLabel() const override { return "Post deleted"; }

private:
    int postId_;
    std::unique_ptr<Post> post_;
    std::vector<std::unique_ptr<Comment>> comments_;
};
