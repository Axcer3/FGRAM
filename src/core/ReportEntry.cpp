#include "core/ReportEntry.h"

#include <istream>
#include <ostream>
#include <vector>

ReportEntry::ReportEntry(const Time& when, std::string kind, int targetId, int reporterId, std::string reason)
    : when_(when.format()), kind_(std::move(kind)), targetId_(targetId), reporterId_(reporterId),
      reason_(std::move(reason)) {}

bool ReportEntry::sameReport(const ReportEntry& o) const {
    return kind_ == o.kind_ && targetId_ == o.targetId_ && reporterId_ == o.reporterId_;
}

std::ostream& operator<<(std::ostream& os, const ReportEntry& e) {
    return os << e.when_ << " | " << e.kind_ << '#' << e.targetId_ << " | reporter user#" << e.reporterId_ << " | "
              << e.reason_;
}

std::istream& operator>>(std::istream& is, ReportEntry& e) {
    std::string line;
    if (!std::getline(is, line)) return is;
    std::vector<std::string> parts;
    std::size_t start = 0;
    for (int i = 0; i < 3; ++i) {
        auto bar = line.find(" | ", start);
        if (bar == std::string::npos) {
            is.setstate(std::ios::failbit);
            return is;
        }
        parts.push_back(line.substr(start, bar - start));
        start = bar + 3;
    }
    parts.push_back(line.substr(start));
    const std::string reporterPrefix = "reporter user#";
    auto hash = parts[1].find('#');
    if (hash == std::string::npos || parts[2].compare(0, reporterPrefix.size(), reporterPrefix) != 0) {
        is.setstate(std::ios::failbit);
        return is;
    }
    try {
        e.when_ = parts[0];
        e.kind_ = parts[1].substr(0, hash);
        e.targetId_ = std::stoi(parts[1].substr(hash + 1));
        e.reporterId_ = std::stoi(parts[2].substr(reporterPrefix.size()));
        e.reason_ = parts[3];
    } catch (...) {
        is.setstate(std::ios::failbit);
    }
    return is;
}
