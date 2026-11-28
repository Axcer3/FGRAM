#pragma once
#include "services/TextLog.h"

// activity.log: one line per important action, newest at the bottom (N3). It is written
// only by ActivityLogListener, which hears the events the managers publish.
class ActivityLog : public TextLog {
public:
    explicit ActivityLog(const FileManager& files) : TextLog(files, "activity.log") {}

    void record(int userId, const std::string& action) const;
    void recordSystem(const std::string& source, const std::string& action) const;
    std::vector<std::string> forUser(int userId, std::size_t maxLines = 100) const;
};
