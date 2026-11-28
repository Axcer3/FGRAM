#pragma once
#include <functional>
#include <string>
#include <vector>

#include "ui/InputState.h"
#include "ui/Navigator.h"
#include "ui/Rect.h"

// Short messages that fade away on their own (T4). A toast may carry one action button
// ("Undo"), which is how every take-back action (I7, M4) is offered. The same class serves
// the whole program, so feedback looks and behaves the same everywhere.
class ToastManager {
public:
    void show(const std::string& message, ToastKind kind);
    void showAction(const std::string& message, const std::string& actionLabel, std::function<void()> action,
                    float seconds);
    void update(InputState& input, float dt, const Rect& column, float bottomOffset);
    void draw(const Rect& column, float bottomOffset) const;
    std::size_t count() const { return toasts_.size(); }
    const std::string& lastMessage() const { return last_; }

private:
    struct Toast {
        std::string text;
        ToastKind kind;
        float ttl;
        std::string actionLabel;
        std::function<void()> action;
    };
    // Where each toast and its button sit, newest at the bottom.
    std::vector<std::pair<Rect, Rect>> layout(const Rect& column, float bottomOffset) const;

    std::vector<Toast> toasts_;
    std::string last_;
};
