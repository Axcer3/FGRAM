#pragma once
#include <iosfwd>
#include <string>

#include "core/Time.h"

// One line of reports.txt (I5): what was reported, who reported it and why.
//     2026-11-28 16:01 | post#12 | reporter user#3 | spam
class ReportEntry {
public:
    ReportEntry() = default;
    ReportEntry(const Time& when, std::string kind, int targetId, int reporterId, std::string reason);

    const std::string& when() const { return when_; }
    const std::string& kind() const { return kind_; }     // "post", "comment" or "account"
    int targetId() const { return targetId_; }
    int reporterId() const { return reporterId_; }
    const std::string& reason() const { return reason_; }
    bool sameReport(const ReportEntry& other) const;      // same reporter, same target

    friend std::ostream& operator<<(std::ostream& os, const ReportEntry& e);
    friend std::istream& operator>>(std::istream& is, ReportEntry& e);   // fails on a malformed line

private:
    std::string when_;
    std::string kind_;
    int targetId_ = 0;
    int reporterId_ = 0;
    std::string reason_;
};
