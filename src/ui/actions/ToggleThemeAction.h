#pragma once
#include "ui/actions/UiAction.h"

// Ctrl+D: switch the theme; every screen follows in the same frame (T1).
class ToggleThemeAction : public UiAction {
public:
    std::string name() const override { return "Light / dark theme"; }
    std::string shortcut() const override { return "Ctrl+D"; }
    bool triggeredBy(const InputState& in) const override;
    bool needsLogin() const override { return false; }
    void run(AppContext& ctx) override;
};
