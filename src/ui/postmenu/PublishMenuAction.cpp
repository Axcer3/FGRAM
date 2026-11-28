#include "ui/postmenu/PublishMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool PublishMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return post.authorId() == me.id() && post.draft();
}

std::string PublishMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return "Publish now";
}

void PublishMenuAction::run(AppContext& ctx, int postId) const {
    PostActions::toastResult(ctx, ctx.services.posts().publishDraft(postId, ctx.me()));
}
