#include "ui/postmenu/ReportMenuAction.h"

#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

bool ReportMenuAction::allowedFor(const Account& me, const Post& post, AppContext& ctx) const {
    (void)me;
    (void)post;
    (void)ctx;
    return post.authorId() != me.id();
}

std::string ReportMenuAction::label(const Post& post, AppContext& ctx) const {
    (void)post;
    (void)ctx;
    return "Report post";
}

void ReportMenuAction::run(AppContext& ctx, int postId) const {
    PostActions::report(ctx, postId);
}
