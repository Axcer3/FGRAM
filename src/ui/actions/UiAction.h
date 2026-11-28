#pragma once
#include <string>

#include "ui/AppContext.h"
#include "ui/InputState.h"

// T3: one program action with two triggers - a keyboard shortcut and a button in the
// settings menu. The key handler and the menu hold the very same objects, so a shortcut can
// never behave differently from its menu entry.
class UiAction {
public:
    virtual ~UiAction() = default;
    virtual std::string name() const = 0;               // the menu label
    virtual std::string shortcut() const = 0;           // shown next to the label, e.g. "Ctrl+N"
    virtual bool triggeredBy(const InputState& in) const = 0;
    virtual bool needsLogin() const { return true; }    // most actions only make sense when signed in
    virtual void run(AppContext& ctx) = 0;
};
