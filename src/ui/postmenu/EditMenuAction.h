#pragma once
#include "ui/postmenu/PostMenuAction.h"

// P5: edit the caption - the account says who may.
class EditMenuAction : public PostMenuAction {
public:
    bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const override;
    std::string label(const Post& post, AppContext& ctx) const override;
    void run(AppContext& ctx, int postId) const override;
};
