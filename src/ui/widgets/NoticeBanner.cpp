#include "ui/widgets/NoticeBanner.h"

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

float NoticeBanner::preferredHeight(float) const { return 72; }

void NoticeBanner::update(InputState& in) {
    trackHover(in, Cursor::Hand);
    if (in.clickIn(bounds_)) ScreenFactory::openBoard(ctx_);
}

void NoticeBanner::draw() const {
    Theme& t = Theme::instance();
    Post* p = ctx_.services.posts().find(postId_);
    if (!p) return;
    Rect card{bounds_.x + Style::kPad, bounds_.y + 6, bounds_.w - 2 * Style::kPad, bounds_.h - 12};
    Gfx::fillRound(card, 12, Theme::mix(t.surface(), t.accent(), 0.12f));
    Gfx::outlineRound(card, 12, 1, t.accent());
    Gfx::icon(Icon::Megaphone, Rect{card.x + 12, card.y + 14, 30, 30}, t.accent(), 2.f);
    float tx = card.x + 52, tw = card.right() - tx - 34;
    Gfx::textIn(Rect{tx, card.y + 8, tw, 18}, "NOTICE  -  " + ctx_.services.users().nameOf(p->authorId()), Style::kFontSmall,
                t.accent(), Align::Left, true);
    Gfx::textIn(Rect{tx, card.y + 28, tw, 22}, p->preview(), Style::kFont, t.text());
    Gfx::icon(Icon::Pin, Rect{card.right() - 28, card.y + 18, 18, 18}, t.subtext(), 1.6f);
}
