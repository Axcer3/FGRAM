#pragma once

class EventBus;

// The usage clock (T5). It counts time spent in the program and, when the limit chosen in the
// settings is reached, announces it on the event bus. It does not know who shows the reminder:
// whoever listens (the UI's toast listener) does.
class UsageTracker {
public:
    explicit UsageTracker(const EventBus& bus) : bus_(bus) {}

    void add(double seconds, int limitMinutes);   // announces UsageReminder each time the limit passes
    int minutes() const { return static_cast<int>(seconds_ / 60.0); }
    void resetReminder() { sinceReminder_ = 0; }

private:
    const EventBus& bus_;
    double seconds_ = 0;
    double sinceReminder_ = 0;
};
