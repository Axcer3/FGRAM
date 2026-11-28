#pragma once

// Every kind of thing that can happen in the app. Interaction events (Like ... Notice) are
// heard by the NotificationManager; every event is heard by the activity log.
enum class EventType {
    Activity,             // a plain line for activity.log
    System,               // something the program itself did
    Moderation,           // an Admin removed something
    LostFoundClaimed,
    GroupRoleChanged,
    // --- interaction (each one creates a notification) ---
    Liked,                // userId liked post targetId of recipientId
    Commented,            // userId commented on post targetId (flag: it is a reply to recipientId)
    Followed,             // userId followed recipientId (flag: it is only a request)
    FollowAccepted,       // userId (the private account) accepted recipientId's request
    Mentioned,            // userId mentioned recipientId in post targetId
    Messaged,             // userId sent a chat message to recipientId (flag: message request)
    Shared,               // userId shared post targetId with recipientId
    StoryReplied,         // userId replied to story targetId of recipientId
    NoticePublished,      // userId published notice post targetId (recipientId 0 = every account)
    Unliked,              // userId took back a like on post targetId
    // --- program signals ---
    NotificationsChanged, // recipientId's notification list or unread count changed
    UsageReminder,        // the usage clock reached the reminder time (targetId = minutes)
    ClockTick             // the program clock moved on (scheduled posts, stories, capsules)
};
