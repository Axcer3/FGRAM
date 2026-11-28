#include "ui/postmenu/ProfileMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool ProfileMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return post.authorId() != me.id();
}

std::string ProfileMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return "View profile";
}

void ProfileMenuAction::run(AppContext& ctx, int postId) const {
    Post* p = ctx.services.posts().find(postId);
    if (p) ScreenFactory::openProfile(ctx, p->authorId());
}
