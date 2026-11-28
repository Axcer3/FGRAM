#pragma once
#include <string>

#include "models/Account.h"
#include "models/Post.h"
#include "ui/AppContext.h"

// I6: one entry of a post's context menu (right-click, or the dots). Each action decides for
// itself whether this person may use it - by asking the account (canEditPost, canDeletePost ...)
// - so the menu never checks a permission and the same menu code serves every account.
class PostMenuAction {
public:
    virtual ~PostMenuAction() = default;
    virtual bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const = 0;
    virtual std::string label(const Post& post, AppContext& ctx) const = 0;
    virtual bool danger() const { return false; }
    virtual void run(AppContext& ctx, int postId) const = 0;
};
