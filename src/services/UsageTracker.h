#pragma once

class EventBus;


class UsageTracker {
public:
    explicit UsageTracker(const EventBus& bus) : bus_(bus) {}

    void add(double seconds, int limitMinutes);   
    int minutes() const { return static_cast<int>(seconds_ / 60.0); }
    void resetReminder() { sinceReminder_ = 0; }

private:
    const EventBus& bus_;
    double seconds_ = 0;
    double sinceReminder_ = 0;
};
