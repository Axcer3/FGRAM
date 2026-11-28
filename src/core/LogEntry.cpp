#include "core/LogEntry.h"

#include <istream>
#include <ostream>

LogEntry::LogEntry(const Time& when, std::string who, std::string action)
    : when_(when.format()), who_(std::move(who)), action_(std::move(action)) {}

std::ostream& operator<<(std::ostream& os, const LogEntry& e) {
    return os << e.when_ << " | " << e.who_ << " | " << e.action_;
}

std::istream& operator>>(std::istream& is, LogEntry& e) {
    std::string line;
    if (!std::getline(is, line)) return is;
    auto a = line.find(" | ");
    auto b = a == std::string::npos ? a : line.find(" | ", a + 3);
    if (b == std::string::npos) {
        is.setstate(std::ios::failbit);
        return is;
    }
    e.when_ = line.substr(0, a);
    e.who_ = line.substr(a + 3, b - a - 3);
    e.action_ = line.substr(b + 3);
    return is;
}
