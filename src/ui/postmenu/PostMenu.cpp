#include "ui/postmenu/PostMenu.h"

#include "ui/postmenu/SaveMenuAction.h"
#include "ui/postmenu/CollectionMenuAction.h"
#include "ui/postmenu/ShareMenuAction.h"
#include "ui/postmenu/PublishMenuAction.h"
#include "ui/postmenu/EditMenuAction.h"
#include "ui/postmenu/PinMenuAction.h"
#include "ui/postmenu/ArchiveMenuAction.h"
#include "ui/postmenu/ProfileMenuAction.h"
#include "ui/postmenu/MuteMenuAction.h"
#include "ui/postmenu/ReportMenuAction.h"
#include "ui/postmenu/DeleteMenuAction.h"

PostMenu::PostMenu() {
    actions_.push_back(std::make_unique<SaveMenuAction>());
    actions_.push_back(std::make_unique<CollectionMenuAction>());
    actions_.push_back(std::make_unique<ShareMenuAction>());
    actions_.push_back(std::make_unique<PublishMenuAction>());
    actions_.push_back(std::make_unique<EditMenuAction>());
    actions_.push_back(std::make_unique<PinMenuAction>());
    actions_.push_back(std::make_unique<ArchiveMenuAction>());
    actions_.push_back(std::make_unique<ProfileMenuAction>());
    actions_.push_back(std::make_unique<MuteMenuAction>());
    actions_.push_back(std::make_unique<ReportMenuAction>());
    actions_.push_back(std::make_unique<DeleteMenuAction>());
}

const PostMenu& PostMenu::instance() {
    static const PostMenu menu;   // one menu, shared by every post card and grid
    return menu;
}

void PostMenu::open(AppContext& ctx, int postId) const {
    Post* p = ctx.services.posts().find(postId);
    Account* me = ctx.meAccount();
    if (!p || !me) return;
    std::vector<MenuItem> items;
    for (const auto& a : actions_) {
        if (!a->allowedFor(*me, *p, ctx)) continue;
        const PostMenuAction* action = a.get();
        items.push_back({a->label(*p, ctx), a->danger(), [&ctx, action, postId] { action->run(ctx, postId); }});
    }
    ctx.nav.menu("Post options", std::move(items));
}
