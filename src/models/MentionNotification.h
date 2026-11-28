#pragma once
#include <string>

#include "models/Notification.h"

// "X mentioned you in a post" (P6).
class MentionNotification : public Notification {
public:
    MentionNotification() = default;
    MentionNotification(int recipientId, int actorId, int postId);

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
