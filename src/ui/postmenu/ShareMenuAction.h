#pragma once
#include "ui/postmenu/PostMenuAction.h"

// I4: send the post to someone in a chat.
class ShareMenuAction : public PostMenuAction {
public:
    bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const override;
    std::string label(const Post& post, AppContext& ctx) const override;
    void run(AppContext& ctx, int postId) const override;
};
