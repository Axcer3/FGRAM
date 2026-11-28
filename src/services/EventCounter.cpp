#include "services/EventCounter.h"

#include "core/Time.h"

void EventCounter::onEvent(const Event& e) { ++counts_[e.type]; }

int EventCounter::count(EventType t) const { auto it = counts_.find(t); return it == counts_.end() ? 0 : it->second; }
