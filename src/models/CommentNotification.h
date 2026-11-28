#pragma once
#include <string>

#include "models/Notification.h"

// "X commented on your post" or "X replied to your comment" (I2).
class CommentNotification : public Notification {
public:
    CommentNotification() = default;
    CommentNotification(int recipientId, int actorId, int postId, const std::string& snippet, bool reply);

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
    std::string snippet_ = "";
    bool reply_ = false;
};
