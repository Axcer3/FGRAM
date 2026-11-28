#include "ui/widgets/HighlightRow.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

HighlightRow::HighlightRow(AppContext& ctx, int ownerId) : ctx_(ctx), ownerId_(ownerId) {
    for (Highlight* h : ctx.services.stories().highlightsOf(ownerId, ctx.me())) ids_.push_back(h->id());
}

Rect HighlightRow::circle(std::size_t i) const {
    float cx = bounds_.x + Style::kPad + 38 + static_cast<float>(i) * 80;
    return Rect{cx - 31, bounds_.y + 8, 62, 62};
}

void HighlightRow::update(InputState& in) {
    for (std::size_t i = 0; i < ids_.size(); ++i) {
        if (circle(i).right() > bounds_.right()) break;
        if (in.hover(circle(i))) in.requestCursor(Cursor::Hand);
        if (in.clickIn(circle(i))) return ScreenFactory::openStories(ctx_, ownerId_, ids_[i]);
    }
}

void HighlightRow::draw() const {
    Theme& t = Theme::instance();
    Gfx::fillRect(bounds_, t.surface());
    StoryManager& sm = ctx_.services.stories();
    for (std::size_t i = 0; i < ids_.size(); ++i) {
        Rect c = circle(i);
        if (c.right() > bounds_.right()) break;
        Highlight* h = sm.findHighlight(ids_[i]);
        if (!h) continue;
        std::vector<Story*> stories = sm.storiesIn(*h);
        Gfx::ring(c.cx(), c.cy(), 31, 2, t.border());
        if (!stories.empty()) {
            Gfx::picture(stories.front()->image(), Rect{c.cx() - 26, c.cy() - 26, 52, 52});
            Gfx::ring(c.cx(), c.cy(), 29, 6, t.surface());   // round the square picture into a circle
        }
        Gfx::textIn(Rect{c.cx() - 38, bounds_.y + 76, 76, 18}, h->title(), Style::kFontSmall, t.text(), Align::Center);
    }
}
