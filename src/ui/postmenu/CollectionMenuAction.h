#pragma once
#include "ui/postmenu/PostMenuAction.h"

// P8: save into a named collection.
class CollectionMenuAction : public PostMenuAction {
public:
    bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const override;
    std::string label(const Post& post, AppContext& ctx) const override;
    void run(AppContext& ctx, int postId) const override;
};
