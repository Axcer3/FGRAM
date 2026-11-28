#include "ui/widgets/PostGridRow.h"

#include "ui/Gfx.h"
#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"

PostGridRow::PostGridRow(AppContext& ctx, std::vector<int> postIds) : ctx_(ctx), ids_(std::move(postIds)) {
    for (int id : ids_) {
        Post* p = ctx_.services.posts().find(id);
        bodies_.push_back(p ? PostBody::create(ctx_, *p) : nullptr);
    }
}

Rect PostGridRow::cell(std::size_t i) const {
    float s = (bounds_.w - 4) / 3;
    return Rect{bounds_.x + static_cast<float>(i) * (s + 2), bounds_.y, s, s};
}

void PostGridRow::update(InputState& in) {
    for (std::size_t i = 0; i < ids_.size(); ++i) {
        if (in.hover(cell(i))) in.requestCursor(Cursor::Hand);
        if (in.rightClickIn(cell(i))) return PostActions::menu(ctx_, ids_[i]);   // I6: same menu everywhere
        if (in.clickIn(cell(i))) return ScreenFactory::openPost(ctx_, ids_[i]);
    }
}

void PostGridRow::draw() const {
    Theme& t = Theme::instance();
    for (std::size_t i = 0; i < ids_.size(); ++i) {
        Post* p = ctx_.services.posts().find(ids_[i]);
        Rect c = cell(i);
        if (!p || !bodies_[i]) {
            Gfx::fillRect(c, t.surfaceAlt());
            continue;
        }
        bodies_[i]->drawThumbnail(c);   // the post's own body draws its tile
        if (p->pinned()) Gfx::icon(Icon::Pin, Rect{c.x + 5, c.y + 5, 18, 18}, Rgba{255, 255, 255, 255}, 1.8f);
        if (!p->isPublished(Time::now())) {
            Gfx::fillRect(Rect{c.x, c.bottom() - 18, c.w, 18}, Rgba{0, 0, 0, 160});
            Gfx::textIn(Rect{c.x, c.bottom() - 18, c.w, 18}, p->draft() ? "Draft" : "Scheduled", 12, Rgba{255, 255, 255, 255}, Align::Center);
        }
    }
}
