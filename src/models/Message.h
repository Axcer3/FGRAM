#pragma once
#include <memory>
#include <string>

#include "core/Time.h"
#include "models/Entity.h"
#include "models/MessageCanvas.h"

// M3: a message moves Sent -> Delivered -> Seen and never back.
enum class MessageStatus { Sent = 0, Delivered = 1, Seen = 2 };

// Abstract direct message (M2). Text, photo, shared-post and story-reply messages are one family:
// each lays itself out on a MessageCanvas, words its own summary line for the chat list and
// says whether it uses a picture file. Messages live inside their Chat (composition).
class Message : public Entity {
public:
    Message() = default;
    Message(int senderId, int receiverId);

    virtual void layout(MessageCanvas& canvas) const = 0;   // what the bubble shows, drawn by the UI
    virtual std::string summary() const = 0;                 // one line for the chat list
    virtual std::string kindName() const = 0;
    virtual std::unique_ptr<Message> clone() const = 0;      // deep copy (used when a Chat is copied)
    virtual bool usesImage(const std::string&) const { return false; }
    virtual int sharedPostId() const { return 0; }          // lets a deleted post be cleaned out of chats

    int senderId() const { return senderId_; }
    int receiverId() const { return receiverId_; }
    const Time& sentAt() const { return sentAt_; }
    MessageStatus status() const { return status_; }
    const std::string& reaction() const { return reaction_; }

    void markDelivered();                               // status only ever moves forward
    void markSeen();
    void react(const std::string& r) { reaction_ = r; }
    // The state, not the screen, decides what is drawn under the bubble.
    std::string statusLabel() const;                    // "Sent", "Delivered", "Seen"
    int statusTicks() const;                            // 1, 2 or 2 filled

    // Ids of messages are a class-wide counter (D1): Chat::add hands out the next one.
    static int nextId() { return nextId_; }
    static int takeId() { return nextId_++; }
    static void noteId(int id) { if (id >= nextId_) nextId_ = id + 1; }

    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    int senderId_ = 0;
    int receiverId_ = 0;
    Time sentAt_;
    MessageStatus status_ = MessageStatus::Sent;
    std::string reaction_;
    static inline int nextId_ = 1;
};
