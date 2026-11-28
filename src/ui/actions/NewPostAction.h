#pragma once
#include "ui/actions/UiAction.h"

// Ctrl+N: open the New post tab.
class NewPostAction : public UiAction {
public:
    std::string name() const override { return "New post"; }
    std::string shortcut() const override { return "Ctrl+N"; }
    bool triggeredBy(const InputState& in) const override;
    bool needsLogin() const override { return true; }
    void run(AppContext& ctx) override;
};
