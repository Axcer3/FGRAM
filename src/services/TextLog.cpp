#include "services/TextLog.h"

#include <sstream>

void TextLog::append(const LogEntry& entry) const { files_.append(name_, entry); }

std::vector<LogEntry> TextLog::entries() const { return files_.readAll<LogEntry>(name_); }

std::vector<std::string> TextLog::lines() const {
    std::vector<std::string> out;
    for (const LogEntry& e : entries()) {
        std::ostringstream os;
        os << e;
        out.push_back(os.str());
    }
    return out;
}
