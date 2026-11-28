#pragma once
#include <string>

#include "core/Time.h"
#include "models/Entity.h"
#include "models/NotificationOpener.h"

// Abstract notification (N1). Each kind words itself, names its icon and acts on its own click.
class Notification : public Entity {
public:
    Notification() = default;
    Notification(int recipientId, int actorId);

    virtual std::string text(const std::string& actorName) const = 0;
    virtual std::string tag() const = 0;                        // icon label: LIKE, COMMENT, FOLLOW, ...
    virtual void open(NotificationOpener& opener) const = 0;    // what a click does
    virtual int postId() const { return 0; }                    // post this refers to (0 = none)
    virtual bool isFollowRequest() const { return false; }      // shows Accept / Decline
    virtual bool sameAs(const Notification&) const { return false; }   // an unread duplicate is not stored twice

    int recipientId() const { return recipientId_; }
    int actorId() const { return actorId_; }
    const Time& createdAt() const { return createdAt_; }
    bool read() const { return read_; }
    void markRead() { read_ = true; }

    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    int recipientId_ = 0;
    int actorId_ = 0;
    Time createdAt_;
    bool read_ = false;
};
