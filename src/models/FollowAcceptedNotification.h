#pragma once
#include <string>

#include "models/Notification.h"

using namespace std;
// "X accepted your follow request" - sent to the requester (R6 integration rule).
class FollowAcceptedNotification : public Notification {
public:
    FollowAcceptedNotification() = default;
    FollowAcceptedNotification(int recipientId, int actorId);

    string text(const string& actorName) const override;
    string tag() const override;
    void open(NotificationOpener& opener) const override;
    int typeTag() const override;
};
