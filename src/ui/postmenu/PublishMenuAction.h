#pragma once
#include "ui/postmenu/PostMenuAction.h"

// C5: publish a draft now (owner only).
class PublishMenuAction : public PostMenuAction {
public:
    bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const override;
    std::string label(const Post& post, AppContext& ctx) const override;
    void run(AppContext& ctx, int postId) const override;
};
