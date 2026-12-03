#include "services/TextLog.h"

#include <sstream>

void TextLog::append(const LogEntry& entry) const
{
    files_.append(name_, entry);
}


std::vector<LogEntry> TextLog::entries() const
{
    return files_.readAll<LogEntry>(name_);
}


std::vector<std::string> TextLog::lines() const
{
    std::vector<std::string> result;

    std::vector<LogEntry> allEntries = entries();

    for (int i = 0; i < allEntries.size(); i++)
    {
        std::ostringstream output;

        output << allEntries[i];

        result.push_back(output.str());
    }

    return result;
}
