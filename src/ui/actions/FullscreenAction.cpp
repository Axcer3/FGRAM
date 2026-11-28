#include "ui/actions/FullscreenAction.h"

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

bool FullscreenAction::triggeredBy(const InputState& in) const { return in.f11; }

void FullscreenAction::run(AppContext& ctx) {
    (void)ctx;
    Gfx::toggleFullscreen();
}
