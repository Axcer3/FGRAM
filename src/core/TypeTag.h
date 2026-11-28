#pragma once
// Type tags written in front of every binary record so that a file holding
// objects of different concrete classes can be read back polymorphically.
namespace TypeTag {
enum : int {
    StudentAccount = 10,
    FacultyAccount = 11,
    SocietyAccount = 12,
    BotAccount = 13,
    AdminAccount = 14,

    PhotoPost = 20,
    TextPost = 21,
    CarouselPost = 22,
    PollPost = 23,
    NoticePost = 24,
    EventPost = 25,
    LostFoundPost = 26,
    TimeCapsulePost = 27,

    Comment = 30,

    TextMessage = 40,
    ShareMessage = 41,
    PhotoMessage = 42,
    StoryReplyMessage = 43,
    Chat = 45,

    LikeNotification = 50,
    CommentNotification = 51,
    FollowNotification = 52,
    MentionNotification = 53,
    MessageNotification = 54,
    FollowAcceptedNotification = 55,
    ShareNotification = 56,
    StoryReplyNotification = 57,
    NoticeNotification = 58,
    DigestNotification = 59,

    Follow = 60,

    Story = 70,
    Highlight = 71,

    StudyGroup = 80,
    SocietyMembers = 81,
    SavedCollection = 82,
};
}
