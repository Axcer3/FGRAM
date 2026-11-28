#pragma once
#include "ui/postmenu/PostMenuAction.h"

// P9: pin to the profile (up to three, enforced by PostManager).
class PinMenuAction : public PostMenuAction {
public:
    bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const override;
    std::string label(const Post& post, AppContext& ctx) const override;
    void run(AppContext& ctx, int postId) const override;
};
