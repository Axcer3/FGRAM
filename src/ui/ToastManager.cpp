#include "ui/ToastManager.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/Style.h"

void ToastManager::show(const std::string& message, ToastKind kind) {
    if (message.empty()) return;
    last_ = message;
    toasts_.push_back(Toast{message, kind, 2.8f, "", {}});
    if (toasts_.size() > 3) toasts_.erase(toasts_.begin());
}

void ToastManager::showAction(const std::string& message, const std::string& actionLabel, std::function<void()> action,
                              float seconds) {
    last_ = message;
    toasts_.push_back(Toast{message, ToastKind::Info, seconds, actionLabel, std::move(action)});
    if (toasts_.size() > 3) toasts_.erase(toasts_.begin());
}

std::vector<std::pair<Rect, Rect>> ToastManager::layout(const Rect& column, float bottomOffset) const {
    std::vector<std::pair<Rect, Rect>> out(toasts_.size());
    float y = column.bottom() - bottomOffset - 16;
    for (std::size_t k = toasts_.size(); k-- > 0;) {
        const Toast& t = toasts_[k];
        float button = t.actionLabel.empty() ? 0.f : Gfx::textWidth(t.actionLabel, Style::kFont) + 24;
        float w = std::min(column.w - 32, Gfx::textWidth(t.text, Style::kFont) + 36 + button);
        y -= 42;
        Rect box{column.cx() - w / 2, y, w, 36};
        Rect btn{box.right() - button - 4, box.y + 4, button, 28};
        out[k] = {box, btn};
        y -= 6;
    }
    return out;
}

void ToastManager::update(InputState& input, float dt, const Rect& column, float bottomOffset) {
    auto rects = layout(column, bottomOffset);
    for (std::size_t i = 0; i < toasts_.size(); ++i) {
        Toast& t = toasts_[i];
        if (t.actionLabel.empty()) continue;
        input.requestTooltip(rects[i].second, t.actionLabel);
        if (input.hover(rects[i].second)) input.requestCursor(Cursor::Hand);
        if (input.clickIn(rects[i].second)) {
            auto action = std::move(t.action);
            t.ttl = 0;
            t.actionLabel.clear();
            if (action) action();
        }
    }
    for (auto& t : toasts_) t.ttl -= dt;
    toasts_.erase(std::remove_if(toasts_.begin(), toasts_.end(), [](const Toast& t) { return t.ttl <= 0; }), toasts_.end());
}

void ToastManager::draw(const Rect& column, float bottomOffset) const {
    Theme& t = Theme::instance();
    auto rects = layout(column, bottomOffset);
    for (std::size_t i = 0; i < toasts_.size(); ++i) {
        const Toast& toast = toasts_[i];
        const Rect& box = rects[i].first;
        Rgba bg = toast.kind == ToastKind::Error ? t.danger() : (toast.kind == ToastKind::Success ? t.success() : Rgba{40, 40, 48, 235});
        unsigned char alpha = static_cast<unsigned char>(std::min(1.f, toast.ttl / 0.4f) * 255);
        bg.a = std::min<unsigned char>(bg.a, alpha);
        Gfx::fillRound(box, 18, bg);
        Rgba white{255, 255, 255, alpha};
        if (toast.actionLabel.empty()) {
            Gfx::textIn(Rect{box.x + 14, box.y, box.w - 28, box.h}, toast.text, Style::kFont, white, Align::Center);
        } else {
            const Rect& btn = rects[i].second;
            Gfx::textIn(Rect{box.x + 14, box.y, btn.x - box.x - 18, box.h}, toast.text, Style::kFont, white, Align::Left);
            Gfx::fillRound(btn, 14, Theme::withAlpha(t.accent(), alpha));
            Gfx::textIn(btn, toast.actionLabel, Style::kFont, white, Align::Center, true);
        }
    }
}
