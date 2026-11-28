#include "services/ReportLog.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "core/Time.h"

Result ReportLog::report(int reporterId, const std::string& kind, int targetId, const std::string& reason) const {
    if (reporterId == 0) return Result::failure("Log in to report content.");
    std::string why = TextUtil::trim(reason);
    if (why.empty()) return Result::failure("Choose a reason.");
    ReportEntry entry(Time::now(), kind, targetId, reporterId, why);
    for (const auto& e : all())
        if (e.sameReport(entry)) return Result::failure("You already reported this.");
    files_.append(kFile, entry);
    return Result::success("Thanks - your report was recorded.");
}

int ReportLog::countFor(const std::string& kind, int targetId) const {
    int n = 0;
    for (const auto& e : all())
        if (e.kind() == kind && e.targetId() == targetId) ++n;
    return n;
}

std::vector<ReportEntry> ReportLog::all() const { return files_.readAll<ReportEntry>(kFile); }

void ReportLog::dismiss(const std::string& kind, int targetId) const {
    auto list = all();
    auto before = list.size();
    list.erase(std::remove_if(list.begin(), list.end(),
                              [&](const ReportEntry& e) { return e.kind() == kind && e.targetId() == targetId; }),
               list.end());
    if (list.size() != before) files_.writeAll(kFile, list);
}
