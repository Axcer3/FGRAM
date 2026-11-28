#include "ui/actions/ToggleThemeAction.h"

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

bool ToggleThemeAction::triggeredBy(const InputState& in) const { return in.ctrlD; }

void ToggleThemeAction::run(AppContext& ctx) {
    (void)ctx;
    ctx.services.settings().toggleTheme();
}
