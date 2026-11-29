#pragma once
#include <string>

#include "models/Notification.h"
using namespace std;
// "X posted a notice" (X2): every account gets one when a notice is published.
class NoticeNotification : public Notification {
public:
    NoticeNotification() = default;
    NoticeNotification(int recipientId, int actorId, int postId, const string& title);

    string text(const string& actorName) const override;
    string tag() const override;
    void open(NotificationOpener& opener) const override;
    int postId() const override { return postId_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int postId_ = 0;
    string title_ = "";
};
