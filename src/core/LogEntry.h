#pragma once
#include <iosfwd>
#include <string>

#include "core/Time.h"

// One line of activity.log or moderation.log: "2026-11-28 16:01 | user#3 | liked post #12".
class LogEntry {
public:
    LogEntry() = default;
    LogEntry(const Time& when, std::string who, std::string action);

    const std::string& when() const { return when_; }
    const std::string& who() const { return who_; }       // "user#3", "system", "startup", ...
    const std::string& action() const { return action_; }

    friend std::ostream& operator<<(std::ostream& os, const LogEntry& e);
    friend std::istream& operator>>(std::istream& is, LogEntry& e);   // fails without the two " | "

private:
    std::string when_;
    std::string who_;
    std::string action_;
};
