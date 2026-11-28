#include "core/Time.h"

#include <ctime>
#include <iomanip>
#include <ostream>
#include <sstream>

static std::tm localTm(long long secs) {
    std::time_t t = static_cast<std::time_t>(secs);
    std::tm out{};
#if defined(_WIN32)
    localtime_s(&out, &t);
#else
    localtime_r(&t, &out);
#endif
    return out;
}

Time Time::now() { return Time(static_cast<long long>(std::time(nullptr))); }

std::string Time::label() const {
    if (!isSet()) return "";
    long long diff = now() - *this;
    if (diff < 0) {  // in the future (scheduled posts, events)
        long long ahead = -diff;
        if (ahead < 3600) return "in " + std::to_string(ahead / 60 + 1) + " min";
        if (ahead < 86400) return "in " + std::to_string(ahead / 3600) + " h";
        long long days = ahead / 86400;
        return "in " + std::to_string(days) + (days == 1 ? " day" : " days");
    }
    if (diff < 60) return "just now";
    if (diff < 3600) return std::to_string(diff / 60) + " min ago";
    std::tm nowTm = localTm(now().secs_), tm = localTm(secs_);
    bool sameDay = nowTm.tm_year == tm.tm_year && nowTm.tm_yday == tm.tm_yday;
    if (sameDay) return std::to_string(diff / 3600) + " h ago";
    Time yesterday = now().plusDays(-1);
    std::tm yTm = localTm(yesterday.secs_);
    if (yTm.tm_year == tm.tm_year && yTm.tm_yday == tm.tm_yday) return "Yesterday";
    char buf[32];
    std::strftime(buf, sizeof buf, "%d %b", &tm);
    return buf;
}

std::string Time::format() const {
    if (!isSet()) return "-";
    std::tm tm = localTm(secs_);
    char buf[32];
    std::strftime(buf, sizeof buf, "%Y-%m-%d %H:%M", &tm);
    return buf;
}

std::string Time::dayKey() const {
    std::tm tm = localTm(secs_);
    char buf[16];
    std::strftime(buf, sizeof buf, "%Y-%m-%d", &tm);
    return buf;
}

long long Time::dayNumber() const { return secs_ / 86400; }

int Time::hourOfDay() const { return localTm(secs_).tm_hour; }

long long operator-(const Time& a, const Time& b) { return a.secs_ - b.secs_; }
bool operator<(const Time& a, const Time& b) { return a.secs_ < b.secs_; }
bool operator>(const Time& a, const Time& b) { return b < a; }
bool operator<=(const Time& a, const Time& b) { return !(b < a); }
bool operator>=(const Time& a, const Time& b) { return !(a < b); }
bool operator==(const Time& a, const Time& b) { return a.secs_ == b.secs_; }
bool operator!=(const Time& a, const Time& b) { return !(a == b); }

std::ostream& operator<<(std::ostream& os, const Time& t) { return os << t.format(); }
