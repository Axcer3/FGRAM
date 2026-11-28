#pragma once
#include <string>

#include "models/Notification.h"

// "X replied to your story" (S4). Opens the chat that holds the reply.
class StoryReplyNotification : public Notification {
public:
    StoryReplyNotification() = default;
    StoryReplyNotification(int recipientId, int actorId, int storyId);

    std::string text(const std::string& actorName) const override;
    std::string tag() const override;
    void open(NotificationOpener& opener) const override;
    int storyId() const { return storyId_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int storyId_ = 0;
};
