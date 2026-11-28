#include "ui/actions/RefreshAction.h"

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

bool RefreshAction::triggeredBy(const InputState& in) const { return in.f5; }

void RefreshAction::run(AppContext& ctx) {
    (void)ctx;
    ctx.nav.refreshAll();
}
