#pragma once
#include <string>
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// Row of story highlights on a profile (R5). Each circle is a Highlight record and plays the
// stories it holds; the first story's picture fills the circle.
class HighlightRow : public Widget {
public:
    HighlightRow(AppContext& ctx, int ownerId);

    bool empty() const { return ids_.empty(); }
    float preferredHeight(float) const override { return 100; }
    void update(InputState& input) override;
    void draw() const override;

private:
    Rect circle(std::size_t i) const;

    AppContext& ctx_;
    int ownerId_;
    std::vector<int> ids_;   // highlight Ids, looked up every frame
};
