#pragma once
#include <iosfwd>
#include <string>

// A point in time (seconds since the Unix epoch) with friendly labels.
class Time {
public:
    Time() : secs_(0) {}
    explicit Time(long long secs) : secs_(secs) {}

    static Time now();

    long long seconds() const { return secs_; }
    bool isSet() const { return secs_ != 0; }

    std::string label() const;    // P7: "just now", "2 min ago", "3 h ago", "Yesterday", "12 Mar"
    std::string format() const;   // "2026-11-19 14:27"
    std::string dayKey() const;   // "2026-11-19"
    long long dayNumber() const;  // whole days since the epoch
    int hourOfDay() const;        // 0..23, local time

    Time plusSeconds(long long s) const { return Time(secs_ + s); }
    Time plusMinutes(long long m) const { return Time(secs_ + m * 60); }
    Time plusHours(long long h) const { return Time(secs_ + h * 3600); }
    Time plusDays(long long d) const { return Time(secs_ + d * 86400); }

    // Non-member friend operators: symmetric, both operands are parameters (P7).
    friend long long operator-(const Time& a, const Time& b);   // seconds between two times
    friend bool operator<(const Time& a, const Time& b);
    friend bool operator>(const Time& a, const Time& b);
    friend bool operator<=(const Time& a, const Time& b);
    friend bool operator>=(const Time& a, const Time& b);
    friend bool operator==(const Time& a, const Time& b);
    friend bool operator!=(const Time& a, const Time& b);
    friend std::ostream& operator<<(std::ostream& os, const Time& t);

private:
    long long secs_;
};
