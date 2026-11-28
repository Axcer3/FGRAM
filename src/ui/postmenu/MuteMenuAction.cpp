#include "ui/postmenu/MuteMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool MuteMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return post.authorId() != me.id();
}

std::string MuteMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return ctx.services.follows().isMuted(ctx.me(), post.authorId()) ? "Unmute author" : "Mute author";
}

void MuteMenuAction::run(AppContext& ctx, int postId) const {
    Post* p = ctx.services.posts().find(postId);
    if (!p) return;
    int a = p->authorId();
    PostActions::toastResult(ctx, ctx.services.follows().setMuted(ctx.me(), a, !ctx.services.follows().isMuted(ctx.me(), a)));
}
