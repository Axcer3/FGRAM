#include "ui/actions/ActionRegistry.h"

#include "ui/actions/BackAction.h"
#include "ui/actions/FullscreenAction.h"
#include "ui/actions/LayoutOverlayAction.h"
#include "ui/actions/NewPostAction.h"
#include "ui/actions/RefreshAction.h"
#include "ui/actions/SwitchTabAction.h"
#include "ui/actions/ToggleThemeAction.h"

ActionRegistry::ActionRegistry() {
    actions_.push_back(std::make_unique<BackAction>());
    actions_.push_back(std::make_unique<NewPostAction>());
    for (int t = 0; t < 5; ++t) actions_.push_back(std::make_unique<SwitchTabAction>(t));
    actions_.push_back(std::make_unique<RefreshAction>());
    actions_.push_back(std::make_unique<ToggleThemeAction>());
    actions_.push_back(std::make_unique<FullscreenAction>());
    actions_.push_back(std::make_unique<LayoutOverlayAction>());
}

bool ActionRegistry::handleKeys(const InputState& in, AppContext& ctx, bool loggedIn, bool modalOpen) const {
    bool ran = false;
    for (const auto& a : actions_) {
        if (!a->triggeredBy(in)) continue;
        if (a->needsLogin() && (!loggedIn || modalOpen)) continue;
        a->run(ctx);
        ran = true;
    }
    return ran;
}
