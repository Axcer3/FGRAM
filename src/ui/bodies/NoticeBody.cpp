#include "ui/bodies/NoticeBody.h"

#include "models/NoticePost.h"
#include "ui/Gfx.h"
#include "ui/Style.h"
#include "ui/widgets/RichText.h"

namespace {
constexpr float kBanner = 34, kSize = Style::kFont;
}

float NoticeBody::height(float width) const {
    Post* p = post();
    if (!p) return 0;
    return kBanner + 16 + RichText::height(p->caption(), width - 2 * Style::kPad, kSize) + 40;
}

void NoticeBody::draw(const Rect& area) const {
    auto* n = dynamic_cast<NoticePost*>(post());
    if (!n) return;
    Theme& t = Theme::instance();
    drawCard(area);
    Rgba banner = n->urgent() ? t.danger() : t.accent();
    Gfx::fillRect(Rect{area.x, area.y, area.w, kBanner}, banner);
    Gfx::icon(Icon::Board, Rect{area.x + 10, area.y + 7, 20, 20}, Rgba{255, 255, 255, 255}, 2.f);
    Gfx::textIn(Rect{area.x + 38, area.y, area.w - 48, kBanner}, n->kindName(), Style::kFont, Rgba{255, 255, 255, 255}, Align::Left, true);
    float y = area.y + kBanner + 14;
    RichText::draw(n->caption(), area.x + Style::kPad, y, area.w - 2 * Style::kPad, kSize, t.text(), t.accent());
    Gfx::text(n->detailLine(), area.x + Style::kPad, area.bottom() - 26, Style::kFontSmall, t.subtext(), true);
}

void NoticeBody::drawThumbnail(const Rect& c) const {
    Post* p = post();
    Theme& t = Theme::instance();
    Gfx::fillRect(c, t.accent());
    Gfx::icon(Icon::Megaphone, Rect{c.x + 6, c.y + 6, 20, 20}, Rgba{255, 255, 255, 255}, 1.8f);
    if (!p) return;
    float y = c.y + 32;
    int lines = 0;
    for (const auto& line : Gfx::wrap(p->caption(), 13, c.w - 12)) {
        if (++lines > 4) break;
        Gfx::text(line, c.x + 6, y, 13, Rgba{255, 255, 255, 255});
        y += 16;
    }
}
