#pragma once
#include "core/Time.h"

// X9: a daily period (in whole hours, local time) during which calm mode keeps quiet. A value
// class with its own rule: it may wrap past midnight (22 -> 7). start == end means "off".
class QuietHours {
public:
    QuietHours() = default;
    QuietHours(int startHour, int endHour);

    bool off() const { return start_ == end_; }
    int start() const { return start_; }
    int end() const { return end_; }
    bool contains(const Time& t) const;   // is t inside the quiet period?

    friend bool operator==(const QuietHours& a, const QuietHours& b);

private:
    int start_ = 0;
    int end_ = 0;
};
