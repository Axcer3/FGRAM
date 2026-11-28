#pragma once
#include <map>
#include "core/Listener.h"

// Counts events by type (used by the "export my data" summary and by tests).
class EventCounter : public Listener {
public:
    void onEvent(const Event& e) override;
    int count(EventType t) const;
private:
    std::map<EventType, int> counts_;
};
    