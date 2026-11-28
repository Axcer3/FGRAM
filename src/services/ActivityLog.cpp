#include "services/ActivityLog.h"

#include <sstream>

#include "core/Time.h"

void ActivityLog::record(int userId, const std::string& action) const {
    append(LogEntry(Time::now(), "user#" + std::to_string(userId), action));
}

void ActivityLog::recordSystem(const std::string& source, const std::string& action) const {
    append(LogEntry(Time::now(), source.empty() ? "system" : source, action));
}

std::vector<std::string> ActivityLog::forUser(int userId, std::size_t maxLines) const {
    std::string who = "user#" + std::to_string(userId);
    std::vector<std::string> out;
    for (const LogEntry& e : entries()) {
        if (e.who() != who) continue;
        std::ostringstream os;
        os << e;
        out.push_back(os.str());
    }
    if (out.size() > maxLines) out.erase(out.begin(), out.end() - static_cast<long>(maxLines));
    return out;
}
