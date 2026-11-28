#pragma once
#include "ui/postmenu/PostMenuAction.h"

// I5: choose a reason; the report joins the Admin queue.
class ReportMenuAction : public PostMenuAction {
public:
    bool allowedFor(const Account& me, const Post& post, AppContext& ctx) const override;
    std::string label(const Post& post, AppContext& ctx) const override;
    bool danger() const override { return true; }
    void run(AppContext& ctx, int postId) const override;
};
