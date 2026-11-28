#include "ui/postmenu/DeleteMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool DeleteMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return me.canDeletePost(post.authorId());
}

std::string DeleteMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return post.authorId() == ctx.me() ? "Delete" : "Delete post (admin)";
}

void DeleteMenuAction::run(AppContext& ctx, int postId) const {
    PostActions::confirmDelete(ctx, postId);
}
