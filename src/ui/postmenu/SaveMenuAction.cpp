#include "ui/postmenu/SaveMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool SaveMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return true;
}

std::string SaveMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return ctx.services.collections().isSaved(ctx.me(), post.id()) ? "Remove from saved" : "Save";
}

void SaveMenuAction::run(AppContext& ctx, int postId) const {
    PostActions::toggleSave(ctx, postId);
}
