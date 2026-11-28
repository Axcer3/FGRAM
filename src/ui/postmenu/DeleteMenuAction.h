#pragma once
#include "ui/postmenu/PostMenuAction.h"

// P5 + I7: delete with undo. The account answers canDeletePost (an Admin may delete any post).
class DeleteMenuAction : public PostMenuAction {
public:
    bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const override;
    std::string label(const Post& post, AppContext& ctx) const override;
    bool danger() const override { return true; }
    void run(AppContext& ctx, int postId) const override;
};
