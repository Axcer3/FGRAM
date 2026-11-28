#pragma once
#include <string>

#include "models/Notification.h"

// "X accepted your follow request" - sent to the requester (R6 integration rule).
class FollowAcceptedNotification : public Notification {
public:
    FollowAcceptedNotification() = default;
    FollowAcceptedNotification(int recipientId, int actorId);

    std::string text(const std::string& actorName) const override;
    std::string tag() const override;
    void open(NotificationOpener& opener) const override;
    int typeTag() const override;
};
