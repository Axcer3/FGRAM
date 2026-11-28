#include "ui/ReminderListener.h"

#include "services/Services.h"

void ReminderListener::onEvent(const Event& e) {
    if (e.type != EventType::UsageReminder) return;
    Account* me = s_.users().current();
    if (me && me->inQuietHours(Time::now())) return;
    nav_.toast("You have been here for " + std::to_string(e.targetId) + " minutes. Time for a break?", ToastKind::Info);
}
