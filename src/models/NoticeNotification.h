#pragma once
#include <string>

#include "models/Notification.h"

// "X posted a notice" (X2): every account gets one when a notice is published.
class NoticeNotification : public Notification {
public:
    NoticeNotification() = default;
    NoticeNotification(int recipientId, int actorId, int postId, const std::string& title);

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
    std::string title_ = "";
};
