#pragma once
#include "core/Time.h"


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
