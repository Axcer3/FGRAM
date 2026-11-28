#pragma once
#include <string>
#include <vector>

#include "models/MessageCanvas.h"
#include "ui/AppContext.h"
#include "core/Rgba.h"
#include "ui/Rect.h"

// The UI's MessageCanvas (M2). A message lays itself out on it; the same canvas measures the
// bubble (draw = false) and then paints it (draw = true), so the bubble never needs to know
// which kind of message it holds. A shared-post card remembers where it was drawn so a click
// on it can open the post.
class BubbleCanvas : public MessageCanvas {
public:
    BubbleCanvas(AppContext& ctx, float x, float y, float maxWidth, bool draw, Rgba ink, Rgba subtle);

    void text(const std::string& paragraph) override;
    void note(const std::string& smallText) override;
    void picture(const std::string& imageRef) override;
    void sharedPost(int postId) override;

    float width() const { return width_; }
    float height() const { return y_ - top_; }
    const std::vector<std::pair<Rect, int>>& postCards() const { return cards_; }

    static constexpr float kTextSize = 15;
    static constexpr float kPicture = 200;

private:
    void grow(float w, float h);

    AppContext& ctx_;
    float x_, y_, top_, maxW_;
    bool draw_;
    Rgba ink_, subtle_;
    float width_ = 0;
    std::vector<std::pair<Rect, int>> cards_;
};
