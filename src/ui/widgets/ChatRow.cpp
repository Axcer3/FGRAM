#include "ui/widgets/ChatRow.h"

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

ChatRow::ChatRow(AppContext& ctx, int otherId, bool request, std::string emptyText)
    : ctx_(ctx), otherId_(otherId), request_(request), emptyText_(std::move(emptyText)) {}

void ChatRow::update(InputState& in) {
    if (in.hover(bounds_)) in.requestCursor(Cursor::Hand);
    if (in.clickIn(bounds_)) ScreenFactory::openChat(ctx_, otherId_);
}

void ChatRow::draw() const {
    Theme& t = Theme::instance();
    int me = ctx_.me();
    Account* a = ctx_.services.users().byId(otherId_);
    const Chat* chat = ctx_.services.messages().chatBetween(me, otherId_);
    std::string line = chat ? chat->summaryLine(me) : emptyText_;
    std::string when = chat ? chat->lastTime().label() : "";
    int unreadCount = chat ? chat->unreadFor(me) : 0;

    Gfx::fillRect(bounds_, t.surface());
    Gfx::line(bounds_.x + 72, bounds_.bottom() - 1, bounds_.right(), bounds_.bottom() - 1, 1, t.border());
    Gfx::avatar(bounds_.x + Style::kPad + 24, bounds_.cy(), 24, a ? a->avatarSeed() : 0, a ? a->displayName() : "?");
    float tx = bounds_.x + Style::kPad + 62;
    float w = bounds_.right() - Style::kPad - tx - 54;
    bool unread = unreadCount > 0;
    Gfx::textIn(Rect{tx, bounds_.y + 12, w, 22}, a ? a->displayName() : "[deleted]", Style::kFont, t.text(), Align::Left, true);
    Gfx::textIn(Rect{tx, bounds_.y + 38, w, 20}, Gfx::ellipsize((request_ ? "Request: " : "") + line, Style::kFontSmall + 1, w),
                Style::kFontSmall + 1, unread ? t.text() : t.subtext(), Align::Left, unread);
    Gfx::textIn(Rect{bounds_.right() - Style::kPad - 50, bounds_.y + 12, 50, 20}, when, Style::kFontSmall, t.subtext(), Align::Right);
    if (unread && !ctx_.calm()) Gfx::badge(bounds_.right() - Style::kPad - 12, bounds_.y + 46, unreadCount, t.accent());
    else if (unread) Gfx::circle(bounds_.right() - Style::kPad - 8, bounds_.y + 46, 5, t.accent());
}
