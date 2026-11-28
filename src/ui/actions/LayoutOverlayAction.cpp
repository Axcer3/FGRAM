#include "ui/actions/LayoutOverlayAction.h"

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

bool LayoutOverlayAction::triggeredBy(const InputState& in) const { return in.f1; }

void LayoutOverlayAction::run(AppContext& ctx) {
    (void)ctx;
    Widget::setLayoutOverlay(!Widget::layoutOverlay());
}
