#pragma once
#include "ui/actions/UiAction.h"

// Esc: return through the screens that were opened (F3).
class BackAction : public UiAction {
public:
    std::string name() const override { return "Back"; }
    std::string shortcut() const override { return "Esc"; }
    bool triggeredBy(const InputState& in) const override;
    bool needsLogin() const override { return false; }
    void run(AppContext& ctx) override;
};
