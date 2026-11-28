#include "ui/postmenu/CollectionMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool CollectionMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return !ctx.services.collections().isSaved(me.id(), post.id());
}

std::string CollectionMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return "Save to collection...";
}

void CollectionMenuAction::run(AppContext& ctx, int postId) const {
    PostActions::saveToCollection(ctx, postId);
}
