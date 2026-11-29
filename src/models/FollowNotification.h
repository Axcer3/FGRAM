#pragma once
#include <string>

#include "models/Notification.h"

using namespace std;
// "X started following you" or, for a private account, "X requested to follow you" (R2, R6).
class FollowNotification : public Notification {
public:
    FollowNotification() = default;
    FollowNotification(int recipientId, int actorId, bool request);

    string text(const string& actorName) const override;
    string tag() const override;
    void open(NotificationOpener& opener) const override;
    bool isFollowRequest() const override { return request_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    bool request_ = false;
};
