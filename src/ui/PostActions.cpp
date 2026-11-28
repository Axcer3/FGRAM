#include "ui/PostActions.h"

#include "ui/ScreenFactory.h"
#include "ui/postmenu/PostMenu.h"

// I7 / M4: every take-back action is offered the same way, for as long as ActionHistory keeps it.
void PostActions::offerUndo(AppContext& ctx, const std::string& message) {
    ctx.nav.toastAction(message, "Undo", [&ctx] { toastResult(ctx, ctx.services.history().undo(ctx.me())); },
                        static_cast<float>(ActionHistory::kWindowSeconds));
}

void PostActions::toastResult(AppContext& ctx, const Result& r) {
    if (!r.message().empty()) ctx.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
    ctx.nav.refreshAll();
}

void PostActions::menu(AppContext& ctx, int postId) { PostMenu::instance().open(ctx, postId); }

void PostActions::editCaption(AppContext& ctx, int postId) {
    Post* q = ctx.services.posts().find(postId);
    if (!q) return;
    ctx.nav.prompt("Edit caption", "Caption", q->caption(), false, [&ctx, postId](const std::string& text) {
        toastResult(ctx, ctx.services.posts().edit(postId, ctx.me(), text));
    });
}

void PostActions::share(AppContext& ctx, int postId) {
    ScreenFactory::pickPerson(ctx, "Send to...", [&ctx, postId](int userId) {
        toastResult(ctx, ctx.services.messages().sendShare(ctx.me(), userId, postId, ""));
    });
}

void PostActions::report(AppContext& ctx, int postId) {
    std::vector<MenuItem> items;
    for (const char* reason : {"Spam", "Inappropriate content", "Harassment", "False information"}) {
        std::string r = reason;
        items.push_back({r, false, [&ctx, postId, r] { toastResult(ctx, ctx.services.posts().report(postId, ctx.me(), r)); }});
    }
    ctx.nav.menu("Why are you reporting this?", std::move(items));
}

void PostActions::saveToCollection(AppContext& ctx, int postId) {
    ctx.nav.prompt("Collection name", "e.g. Study material", "", false, [&ctx, postId](const std::string& name) {
        toastResult(ctx, ctx.services.posts().toggleSave(postId, ctx.me(), name));
    });
}

void PostActions::toggleSave(AppContext& ctx, int postId) {
    toastResult(ctx, ctx.services.posts().toggleSave(postId, ctx.me()));
}

void PostActions::confirmDelete(AppContext& ctx, int postId) {
    ctx.nav.confirm("Delete post?", "Its comments, likes and notifications will be removed too.", "Delete", true, [&ctx, postId] {
        Result r = ctx.services.posts().remove(postId, ctx.me());
        if (!r) return toastResult(ctx, r);
        ctx.nav.refreshAll();
        offerUndo(ctx, r.message());
    });
}
