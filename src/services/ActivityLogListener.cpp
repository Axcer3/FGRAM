#include "services/ActivityLogListener.h"

ActivityLogListener::ActivityLogListener(const ActivityLog& log) : log_(log) {}

// N3: the log is never told directly by a screen; it hears every event the managers publish.
void ActivityLogListener::onEvent(const Event& e) {
    if (e.isSignal() || e.text.empty()) return;   // clock ticks and badge updates are not actions
    if (e.userId > 0) log_.record(e.userId, e.text);
    else log_.recordSystem(e.source, e.text);
}
