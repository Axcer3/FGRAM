#pragma once
#include <string>
#include <vector>

#include "core/ReportEntry.h"
#include "core/Result.h"
#include "services/FileManager.h"

// reports.txt (I5): the Admin queue. One ReportEntry line per report (reported post or
// comment or account, the reporter and the reason). This manager owns the queue; the Admin
// screen only reads all().
class ReportLog {
public:
    static constexpr const char* kFile = "reports.txt";

    explicit ReportLog(const FileManager& files) : files_(files) {}

    Result report(int reporterId, const std::string& kind, int targetId, const std::string& reason) const;
    int countFor(const std::string& kind, int targetId) const;
    std::vector<ReportEntry> all() const;           // oldest first
    void dismiss(const std::string& kind, int targetId) const;   // Admin handled it
    void removeFor(const std::string& kind, int targetId) const { dismiss(kind, targetId); }

private:
    const FileManager& files_;
};
