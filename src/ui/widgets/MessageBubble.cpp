#include "ui/widgets/MessageBubble.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/BubbleCanvas.h"

namespace {
constexpr float kPadIn = 12;
}

MessageBubble::MessageBubble(AppContext& ctx, int messageId, bool showStatus)
    : ctx_(ctx), id_(messageId), showStatus_(showStatus) {}

Message* MessageBubble::message() const {
    Chat* c = ctx_.services.messages().chatOfMessage(id_);
    return c ? c->find(id_) : nullptr;
}

Rect MessageBubble::bubbleRect(const Rect& b, const Message& m) const {
    float maxW = b.w * 0.74f - 2 * kPadIn;
    Theme& t = Theme::instance();
    BubbleCanvas measure(ctx_, 0, 0, maxW, false, t.text(), t.subtext());
    m.layout(measure);   // the message lays itself out; here we only measure it
    float w = measure.width() + 2 * kPadIn, h = measure.height() + 2 * 9;
    bool mine = m.senderId() == ctx_.me();
    float x = mine ? b.right() - Style::kPad - w : b.x + Style::kPad;
    return Rect{x, b.y + 4, w, h};
}

float MessageBubble::preferredHeight(float width) const {
    Message* m = message();
    if (!m) return 0;
    Rect r = bubbleRect(Rect{0, 0, width, 0}, *m);
    return r.h + 8 + (m->reaction().empty() ? 0.f : 10.f) + (showStatus_ ? 18.f : 0.f);
}

void MessageBubble::update(InputState& in) {
    Message* m = message();
    if (!m) return;
    Rect bubble = bubbleRect(bounds_, *m);
    // A click on a shared-post card opens the post; anywhere else on the bubble opens the menu.
    Theme& t = Theme::instance();
    BubbleCanvas probe(ctx_, bubble.x + kPadIn, bubble.y + 9, bounds_.w * 0.74f - 2 * kPadIn, false, t.text(), t.subtext());
    m->layout(probe);
    for (const auto& card : probe.postCards()) {
        if (in.hover(card.first)) in.requestCursor(Cursor::Hand);
        if (in.clickIn(card.first)) {
            if (ctx_.services.posts().find(card.second)) ScreenFactory::openPost(ctx_, card.second);
            return;
        }
    }
    if (!in.clickIn(bubble)) return;
    int id = id_, me = ctx_.me();
    std::vector<MenuItem> items;
    for (const char* r : {"+1", "<3", ":D", "!!", "ok"}) {
        std::string reaction = r;
        items.push_back({"React  " + reaction, false, [&ctx = ctx_, id, reaction] {
            Result res = ctx.services.messages().react(id, ctx.me(), reaction);
            if (!res) ctx.nav.toast(res.message(), ToastKind::Error);
            ctx.nav.refreshAll();
        }});
    }
    if (!m->reaction().empty())
        items.push_back({"Clear reaction", false, [&ctx = ctx_, id] {
            ctx.services.messages().react(id, ctx.me(), "");
            ctx.nav.refreshAll();
        }});
    if (m->senderId() == me)
        items.push_back({"Unsend", true, [&ctx = ctx_, id] {
            Result r = ctx.services.messages().unsend(id, ctx.me());
            ctx.nav.refreshAll();
            if (!r) return ctx.nav.toast(r.message(), ToastKind::Error);
            PostActions::offerUndo(ctx, r.message());   // M4: the same take-back as I7
        }});
    ctx_.nav.menu("Message", std::move(items));
}

void MessageBubble::draw() const {
    Message* m = message();
    if (!m) return;
    Theme& t = Theme::instance();
    Rect bubble = bubbleRect(bounds_, *m);
    bool mine = m->senderId() == ctx_.me();
    Gfx::fillRound(bubble, 16, mine ? t.accent() : t.surfaceAlt());
    Rgba fg = mine ? t.accentText() : t.text();
    Rgba subtle = mine ? Theme::withAlpha(t.accentText(), 200) : t.subtext();
    BubbleCanvas paint(ctx_, bubble.x + kPadIn, bubble.y + 9, bounds_.w * 0.74f - 2 * kPadIn, true, fg, subtle);
    m->layout(paint);   // the message draws itself through the canvas
    if (!m->reaction().empty()) {
        float w = Gfx::textWidth(m->reaction(), 12) + 14;
        float x = mine ? bubble.x : bubble.right() - w;
        Gfx::fillRound(Rect{x, bubble.bottom() - 6, w, 18}, 9, t.surface());
        Gfx::outlineRound(Rect{x, bubble.bottom() - 6, w, 18}, 9, 1, t.border());
        Gfx::textIn(Rect{x, bubble.bottom() - 6, w, 18}, m->reaction(), 12, t.text(), Align::Center, true);
    }
    if (showStatus_ && mine) {   // M3: the state decides the label and the ticks
        float sy = bubble.bottom() + (m->reaction().empty() ? 2.f : 12.f);
        std::string ticks = m->statusTicks() == 1 ? "v" : "vv";
        Rgba col = m->status() == MessageStatus::Seen ? t.accent() : t.subtext();
        Gfx::textIn(Rect{bounds_.x, sy, bounds_.w - Style::kPad, 16}, m->statusLabel() + " " + ticks + "  " + m->sentAt().label(),
                    Style::kFontSmall - 1, col, Align::Right);
    }
}
