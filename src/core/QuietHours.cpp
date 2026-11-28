#include "core/QuietHours.h"

QuietHours::QuietHours(int startHour, int endHour)
    : start_(((startHour % 24) + 24) % 24), end_(((endHour % 24) + 24) % 24) {}

bool QuietHours::contains(const Time& t) const {
    if (off()) return false;
    int h = t.hourOfDay();
    return start_ < end_ ? (h >= start_ && h < end_) : (h >= start_ || h < end_);
}

bool operator==(const QuietHours& a, const QuietHours& b) { return a.start_ == b.start_ && a.end_ == b.end_; }
