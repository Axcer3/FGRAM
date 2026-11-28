#pragma once
#include "ui/postmenu/PostMenuAction.h"

// R4: mute hides the author's posts from your feed.
class MuteMenuAction : public PostMenuAction {
public:
    bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const override;
    std::string label(const Post& post, AppContext& ctx) const override;
    void run(AppContext& ctx, int postId) const override;
};
