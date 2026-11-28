#include "ui/postmenu/ShareMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool ShareMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return !post.draft();
}

std::string ShareMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return "Share in a message";
}

void ShareMenuAction::run(AppContext& ctx, int postId) const {
    PostActions::share(ctx, postId);
}
