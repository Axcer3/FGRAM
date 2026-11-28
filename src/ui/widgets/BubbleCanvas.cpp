#include "ui/widgets/BubbleCanvas.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/Style.h"

BubbleCanvas::BubbleCanvas(AppContext& ctx, float x, float y, float maxWidth, bool draw, Rgba ink, Rgba subtle)
    : ctx_(ctx), x_(x), y_(y), top_(y), maxW_(maxWidth), draw_(draw), ink_(ink), subtle_(subtle) {}

void BubbleCanvas::grow(float w, float h) {
    width_ = std::max(width_, w);
    y_ += h;
}

void BubbleCanvas::text(const std::string& paragraph) {
    float lh = Gfx::lineHeight(kTextSize);
    float widest = 0;
    for (const auto& line : Gfx::wrap(paragraph, kTextSize, maxW_)) {
        if (draw_) Gfx::text(line, x_, y_, kTextSize, ink_);
        widest = std::max(widest, Gfx::textWidth(line, kTextSize));
        grow(widest, lh);
    }
}

void BubbleCanvas::note(const std::string& smallText) {
    float size = Style::kFontSmall;
    if (draw_) Gfx::text(smallText, x_, y_, size, subtle_);
    grow(Gfx::textWidth(smallText, size), Gfx::lineHeight(size) + 2);
}

void BubbleCanvas::picture(const std::string& imageRef) {
    float side = std::min(kPicture, maxW_);
    if (draw_) Gfx::picture(imageRef, Rect{x_, y_ + 2, side, side});
    grow(side, side + 6);
}

void BubbleCanvas::sharedPost(int postId) {
    float w = std::min(maxW_, 240.f), h = 58;
    Rect card{x_, y_ + 2, w, h};
    if (draw_) {
        Theme& t = Theme::instance();
        Post* p = ctx_.services.posts().find(postId);
        Gfx::fillRound(card, 10, t.surface());
        Gfx::outlineRound(card, 10, 1, t.border());
        if (p) {
            std::vector<std::string> pics = p->images();
            float tx = card.x + 10;
            if (!pics.empty()) {
                Gfx::picture(pics.front(), Rect{card.x + 6, card.y + 6, h - 12, h - 12}, p->filters());
                tx = card.x + h;
            }
            float tw = card.right() - tx - 8;
            Gfx::textIn(Rect{tx, card.y + 8, tw, 18}, ctx_.services.users().nameOf(p->authorId()), Style::kFontSmall, t.text(),
                        Align::Left, true);
            Gfx::textIn(Rect{tx, card.y + 30, tw, 18}, Gfx::ellipsize(p->preview(), Style::kFontSmall, tw), Style::kFontSmall,
                        t.subtext());
        } else {
            Gfx::textIn(card, "Post no longer available", Style::kFontSmall, t.subtext(), Align::Center);
        }
    }
    cards_.push_back({card, postId});
    grow(w, h + 6);
}
