#include "ui/postmenu/ArchiveMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool ArchiveMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return post.authorId() == me.id();
}

std::string ArchiveMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return post.archived() ? "Unarchive" : "Archive";
}

void ArchiveMenuAction::run(AppContext& ctx, int postId) const {
    Post* p = ctx.services.posts().find(postId);
    if (p) PostActions::toastResult(ctx, ctx.services.posts().setArchived(postId, ctx.me(), !p->archived()));
}
