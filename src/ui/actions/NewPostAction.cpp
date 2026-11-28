#include "ui/actions/NewPostAction.h"

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

bool NewPostAction::triggeredBy(const InputState& in) const { return in.ctrlN; }

void NewPostAction::run(AppContext& ctx) {
    (void)ctx;
    ctx.nav.switchTab(2);
}
