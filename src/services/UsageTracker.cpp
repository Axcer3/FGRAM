#include "services/UsageTracker.h"

#include "core/EventBus.h"

void UsageTracker::add(double seconds, int limitMinutes) {
    seconds_ += seconds;
    sinceReminder_ += seconds;
    if (limitMinutes <= 0 || sinceReminder_ < limitMinutes * 60.0) return;
    sinceReminder_ = 0;
    bus_.publish(Event::signal(EventType::UsageReminder, 0, minutes()));
}
