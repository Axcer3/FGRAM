#include "ui/actions/BackAction.h"

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

bool BackAction::triggeredBy(const InputState& in) const { return in.escape && !in.anyFocus(); }

void BackAction::run(AppContext& ctx) {
    (void)ctx;
    ctx.nav.back();
}
