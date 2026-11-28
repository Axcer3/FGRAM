#pragma once
#include "ui/actions/UiAction.h"

// F11: full screen on and off (T2).
class FullscreenAction : public UiAction {
public:
    std::string name() const override { return "Full screen"; }
    std::string shortcut() const override { return "F11"; }
    bool triggeredBy(const InputState& in) const override;
    bool needsLogin() const override { return false; }
    void run(AppContext& ctx) override;
};
