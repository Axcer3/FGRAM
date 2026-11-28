#include "ui/postmenu/EditMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool EditMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return me.canEditPost(post.authorId());
}

std::string EditMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return "Edit caption";
}

void EditMenuAction::run(AppContext& ctx, int postId) const {
    PostActions::editCaption(ctx, postId);
}
