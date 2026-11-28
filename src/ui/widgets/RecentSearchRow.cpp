#include "ui/widgets/RecentSearchRow.h"

#include "ui/Gfx.h"
#include "ui/Style.h"

RecentSearchRow::RecentSearchRow(std::string query, std::function<void()> onOpen, std::function<void()> onRemove)
    : query_(std::move(query)), onOpen_(std::move(onOpen)), onRemove_(std::move(onRemove)) {}

Rect RecentSearchRow::removeRect() const { return Rect{bounds_.right() - Style::kPad - 28, bounds_.y + 6, 28, 28}; }

void RecentSearchRow::update(InputState& in) {
    if (in.hover(removeRect())) {
        in.requestCursor(Cursor::Hand);
        in.requestTooltip(removeRect(), "Remove from recent searches");
    }
    if (in.clickIn(removeRect())) {
        if (onRemove_) onRemove_();
        return;
    }
    trackHover(in, Cursor::Hand);
    if (in.clickIn(bounds_) && onOpen_) onOpen_();
}

void RecentSearchRow::draw() const {
    Theme& t = Theme::instance();
    Gfx::icon(Icon::Search, Rect{bounds_.x + Style::kPad, bounds_.y + 11, 18, 18}, t.subtext(), 1.6f);
    Gfx::textIn(Rect{bounds_.x + Style::kPad + 28, bounds_.y, bounds_.w - 2 * Style::kPad - 64, bounds_.h}, query_, Style::kFont,
                t.text());
    Gfx::icon(Icon::Close, Rect{removeRect().x + 6, removeRect().y + 6, 16, 16}, t.subtext(), 1.6f);
}
