#include "ui/postmenu/PinMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool PinMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return post.authorId() == me.id();
}

std::string PinMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return post.pinned() ? "Unpin from profile" : "Pin to profile";
}

void PinMenuAction::run(AppContext& ctx, int postId) const {
    Post* p = ctx.services.posts().find(postId);
    if (p) PostActions::toastResult(ctx, ctx.services.posts().setPinned(postId, ctx.me(), !p->pinned()));
}
