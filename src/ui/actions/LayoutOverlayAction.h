#pragma once
#include "ui/actions/UiAction.h"

// F1: outline every widget and the 480 px column, to check the layout.
class LayoutOverlayAction : public UiAction {
public:
    std::string name() const override { return "Layout overlay"; }
    std::string shortcut() const override { return "F1"; }
    bool triggeredBy(const InputState& in) const override;
    bool needsLogin() const override { return false; }
    void run(AppContext& ctx) override;
};
