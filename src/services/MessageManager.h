#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/EventType.h"
#include "core/Result.h"
#include "core/Time.h"
#include "models/Chat.h"
#include "models/Message.h"
#include "services/AccountDataOwner.h"

class Services;

// Direct messages (M1-M6, I4, S4): chats, delivery status, reactions, requests and the
// practice partner. Every kind of message is delivered through deliver(), so photo, shared-post
// and story-reply messages travel the same way as text.
class MessageManager : public AccountDataOwner {
public:
    explicit MessageManager(Services& s) : s_(s) {}

    Result sendText(int from, int to, const std::string& text);
    Result sendPhoto(int from, int to, const std::string& image, const std::string& caption);
    Result sendShare(int from, int to, int postId, const std::string& note);
    Result sendStoryReply(int from, int storyId, const std::string& text);

    Chat* chatBetween(int a, int b) const;                     // nullptr when they never talked
    Chat* chatOfMessage(int messageId) const;
    std::vector<Message*> thread(int a, int b) const;          // oldest first
    std::vector<Chat*> chats(int userId, bool requests) const; // newest conversation first
    int unreadCount(int userId) const;                         // outside the requests folder
    int requestCount(int userId) const;
    bool isRequest(int viewer, int other) const;               // M5: the visibility rule decides
    void markSeen(int viewer, int other);

    Result react(int messageId, int userId, const std::string& reaction);  // "" clears it; undoable
    Result unsend(int messageId, int userId);                               // undoable
    Result acceptRequest(int viewer, int other);
    Result declineRequest(int viewer, int other);

    void deliverDue(const Time& now);   // M6: the practice partner's replies, a moment after the message
    void removeSharesOf(int postId);    // a deleted post leaves the chats it was shared in
    void removeAllFor(int userId) override;
    void save();

private:
    struct PendingReply {
        int from;
        int to;
        std::string text;
        Time due;
    };
    static constexpr int kBotDelaySeconds = 2;

    Result validate(int from, int to) const;
    Result deliver(std::unique_ptr<Message> msg, EventType kind, int targetId, const std::string& logText);
    Chat& chatFor(int a, int b);

    Services& s_;
    std::vector<PendingReply> pending_;
};
