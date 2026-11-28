#pragma once
#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// X2 / screen 02: the newest notice, pinned above the feed. A click opens the campus board.
class NoticeBanner : public Widget {
public:
    NoticeBanner(AppContext& ctx, int postId) : ctx_(ctx), postId_(postId) {}

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    AppContext& ctx_;
    int postId_;
};
