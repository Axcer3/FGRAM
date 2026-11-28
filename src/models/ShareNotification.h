#pragma once
#include <string>

#include "models/Notification.h"

// "X shared a post with you" (I4). Opens the chat where the shared post is.
class ShareNotification : public Notification {
public:
    ShareNotification() = default;
    ShareNotification(int recipientId, int actorId, int postId);

    std::string text(const std::string& actorName) const override;
    std::string tag() const override;
    void open(NotificationOpener& opener) const override;
    int postId() const override { return postId_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int postId_ = 0;
};
