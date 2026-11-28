#pragma once
#include <memory>
#include <vector>

#include "ui/AppContext.h"
#include "ui/bodies/PostBody.h"
#include "ui/widgets/Widget.h"

// Up to three square post tiles in a row (Explore grid, profile grid, search results). Each tile
// is drawn by the post's own body (PostBody::drawThumbnail): the polymorphic draw is written once.
class PostGridRow : public Widget {
public:
    PostGridRow(AppContext& ctx, std::vector<int> postIds);

    float preferredHeight(float width) const override { return (width - 4) / 3 + 2; }
    void update(InputState& input) override;
    void draw() const override;

private:
    Rect cell(std::size_t i) const;
    AppContext& ctx_;
    std::vector<int> ids_;
    std::vector<std::unique_ptr<PostBody>> bodies_;
};
