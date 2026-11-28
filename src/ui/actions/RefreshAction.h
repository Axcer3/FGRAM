#pragma once
#include "ui/actions/UiAction.h"

// F5: rebuild every open screen.
class RefreshAction : public UiAction {
public:
    std::string name() const override { return "Refresh"; }
    std::string shortcut() const override { return "F5"; }
    bool triggeredBy(const InputState& in) const override;
    bool needsLogin() const override { return true; }
    void run(AppContext& ctx) override;
};
