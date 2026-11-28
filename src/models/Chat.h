#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "models/Entity.h"
#include "models/Message.h"

// M1: one conversation between two accounts. The chat owns its messages (composition): they
// are stored inside it in messages.dat, deleted with it, and deep-copied when it is copied.
// It computes its own summary line and unread count, so a chat-list row is drawn from the
// chat object and the screen assembles nothing.
class Chat : public Entity {
public:
    Chat() = default;
    Chat(int personA, int personB);
    Chat(const Chat& other);                 // deep copy: every message is cloned
    Chat& operator=(const Chat& other);
    Chat(Chat&&) noexcept = default;
    Chat& operator=(Chat&&) noexcept = default;
    ~Chat() override = default;              // the unique_ptrs delete the messages

    int typeTag() const override;

    bool between(int a, int b) const;
    bool includes(int accountId) const { return a_ == accountId || b_ == accountId; }
    int other(int me) const { return me == a_ ? b_ : a_; }

    Message* add(std::unique_ptr<Message> m);       // takes ownership and gives the message its Id
    std::unique_ptr<Message> take(int messageId);    // hands one message back (unsend, with undo)
    Message* find(int messageId) const;
    std::vector<Message*> messages() const;          // oldest first
    bool empty() const { return messages_.empty(); }
    int removeIf(const std::function<bool(const Message&)>& pred);

    const Message* last() const;
    Time lastTime() const;
    int unreadFor(int userId) const;                 // messages to userId not yet seen
    std::string summaryLine(int viewerId) const;     // "You: see you at 3" / "Shared a post"
    bool markSeenBy(int viewerId);                   // false when nothing changed
    bool sentBy(int accountId) const;                // has this person written in the chat?

    void write(BinaryWriter& out) const override;
    void read(BinaryReader& in) override;

private:
    int a_ = 0;
    int b_ = 0;
    std::vector<std::unique_ptr<Message>> messages_;
};
