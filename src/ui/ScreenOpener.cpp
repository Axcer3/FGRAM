#include "ui/ScreenOpener.h"

#include "ui/ScreenFactory.h"

void ScreenOpener::openPost(int postId) {
    if (ctx_.services.posts().find(postId)) ScreenFactory::openPost(ctx_, postId);
    else ctx_.nav.toast("That post is no longer available.");
}

void ScreenOpener::openProfile(int accountId) { ScreenFactory::openProfile(ctx_, accountId); }

void ScreenOpener::openChat(int accountId) { ScreenFactory::openChat(ctx_, accountId); }
