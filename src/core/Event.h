#pragma once
#include <string>

#include "core/EventType.h"

// Something that happened in the app. Managers publish events; they do not know (or care)
// who is listening (Observer pattern). Each event carries one human-readable line for the log.
struct Event {
    EventType type = EventType::Activity;
    int userId = 0;          // who did it; 0 = the program itself
    int targetId = 0;        // post / comment / story / group the event is about, if any
    std::string source;      // for userId == 0: "system", "startup", ...
    std::string text;        // one line for activity.log
    int recipientId = 0;     // the person the event is aimed at (interaction events)
    bool flag = false;       // kind-specific extra: reply, request, ...
    std::string detail;      // kind-specific text: a comment snippet, a notice title, ...

    static Event activity(int user, const std::string& text, int target = 0);
    static Event system(const std::string& source, const std::string& text);
    static Event moderation(int adminId, const std::string& text, int target = 0);
    static Event lostFoundClaimed(int user, int postId);
    static Event groupRole(int user, int groupId, const std::string& text);
    // Interaction: one factory for every kind, so every interaction event has the same shape.
    static Event interaction(EventType type, int actor, int recipient, int target, const std::string& text,
                             bool flag = false, const std::string& detail = "");
    static Event signal(EventType type, int recipient, int target = 0);

    bool isInteraction() const;   // Liked ... NoticePublished
    bool isSignal() const;        // NotificationsChanged, UsageReminder, ClockTick: not logged
};
