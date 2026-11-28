#pragma once
#include "ui/actions/UiAction.h"

// Ctrl+1 .. Ctrl+5: jump to one of the five tabs.
class SwitchTabAction : public UiAction {
public:
    explicit SwitchTabAction(int tab) : tab_(tab) {}
    std::string name() const override;
    std::string shortcut() const override { return "Ctrl+" + std::to_string(tab_ + 1); }
    bool triggeredBy(const InputState& in) const override { return in.ctrlDigit == tab_ + 1; }
    void run(AppContext& ctx) override { ctx.nav.switchTab(tab_); }

private:
    int tab_;
};
