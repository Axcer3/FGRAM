#pragma once
#include <memory>
#include <vector>

#include "ui/actions/UiAction.h"

// T3: owns every UiAction. The main loop asks it which action this frame's keys trigger; the
// settings screen lists the same objects as buttons. One action, two triggers.
class ActionRegistry {
public:
    ActionRegistry();

    const std::vector<std::unique_ptr<UiAction>>& all() const { return actions_; }
    // Runs the actions this frame's keys ask for. Returns true when one ran.
    bool handleKeys(const InputState& in, AppContext& ctx, bool loggedIn, bool modalOpen) const;

private:
    std::vector<std::unique_ptr<UiAction>> actions_;
};
