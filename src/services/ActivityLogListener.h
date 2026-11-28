#pragma once
#include "services/ActivityLog.h"
#include "core/Listener.h"

// Writes every event as one line of activity.log.
class ActivityLogListener : public Listener {
public:
    explicit ActivityLogListener(const ActivityLog& log);
    void onEvent(const Event& e) override;
private:
    const ActivityLog& log_;
};
    