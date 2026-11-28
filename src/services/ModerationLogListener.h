#pragma once
#include "services/TextLog.h"
#include "core/Listener.h"

// Keeps a separate audit trail (moderation.log) of what administrators remove.
class ModerationLogListener : public Listener {
public:
    explicit ModerationLogListener(const TextLog& log);
    void onEvent(const Event& e) override;
private:
    const TextLog& log_;
};
    