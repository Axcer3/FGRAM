#include "ui/bodies/EventBody.h"

#include "models/EventPost.h"
#include "ui/Gfx.h"
#include "ui/Style.h"

namespace {
constexpr float kTitle = 21;
}

float EventBody::height(float width) const {
    Post* p = post();
    if (!p) return 0;
    return 24 + static_cast<float>(Gfx::wrap(p->caption(), kTitle, width - 2 * Style::kPad - 40).size()) * Gfx::lineHeight(kTitle) + 62 + 56;
}

namespace {
const Rsvp kAnswers[3] = {Rsvp::Going, Rsvp::Maybe, Rsvp::CantGo};
const char* const kLabels[3] = {"Going", "Maybe", "Can't"};
}  // namespace

Rect EventBody::answerRect(const Rect& area, int i) const {
    float w = (area.w - 2 * Style::kPad - 16) / 3;
    return Rect{area.x + Style::kPad + static_cast<float>(i) * (w + 8), area.bottom() - 52, w, 38};
}

bool EventBody::update(InputState& in, const Rect& area) {
    for (int i = 0; i < 3; ++i)
        if (in.clickIn(answerRect(area, i))) {
            Result r = ctx_.services.posts().rsvp(postId_, ctx_.me(), kAnswers[i]);
            ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
            return true;
        }
    return false;
}

void EventBody::draw(const Rect& area) const {
    auto* ev = dynamic_cast<EventPost*>(post());
    if (!ev) return;
    Theme& t = Theme::instance();
    Time now = Time::now();
    drawCard(area);
    Gfx::fillRect(Rect{area.x, area.y, 6, area.h}, ev->isOver(now) ? t.subtext() : t.accent());
    Gfx::icon(Icon::Calendar, Rect{area.x + Style::kPad + 2, area.y + 18, 28, 28}, t.accent(), 2.f);
    float y = area.y + 20;
    for (const auto& line : Gfx::wrap(ev->caption(), kTitle, area.w - 2 * Style::kPad - 40)) {
        Gfx::text(line, area.x + Style::kPad + 40, y, kTitle, t.text(), true);
        y += Gfx::lineHeight(kTitle);
    }
    y += 6;
    Gfx::text("Where: " + ev->venue(), area.x + Style::kPad + 40, y, Style::kFont, t.subtext());
    Gfx::text("When:  " + ev->startsAt().format() + (ev->isOver(now) ? "  (over)" : "  (" + ev->startsAt().label() + ")"),
              area.x + Style::kPad + 40, y + 22, Style::kFont, t.subtext());

    Rsvp mine = ev->answerOf(ctx_.me());
    for (int i = 0; i < 3; ++i) {
        Rect r = answerRect(area, i);
        bool chosen = mine == kAnswers[i];
        Gfx::fillRound(r, 10, chosen ? t.accent() : t.surface());
        Gfx::outlineRound(r, 10, 1, chosen ? t.accent() : t.border());
        Gfx::textIn(r, std::string(kLabels[i]) + "  " + std::to_string(ev->count(kAnswers[i])), Style::kFont,
                    chosen ? t.accentText() : t.text(), Align::Center, chosen);
    }
}
