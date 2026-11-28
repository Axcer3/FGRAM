#pragma once
#include "core/Event.h"

// Interface for anything that wants to hear about events (Observer pattern).
class Listener {
public:
    virtual ~Listener() = default;
    virtual void onEvent(const Event& e) = 0;
};
