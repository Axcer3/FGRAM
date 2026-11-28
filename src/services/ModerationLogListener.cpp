#include "services/ModerationLogListener.h"

#include "core/Time.h"

ModerationLogListener::ModerationLogListener(const TextLog& log) : log_(log) {}

void ModerationLogListener::onEvent(const Event& e) {
    if (e.type != EventType::Moderation) return;
    log_.append(LogEntry(Time::now(), "admin#" + std::to_string(e.userId), e.text));
}
