#include "models/FollowAcceptedNotification.h"

#include "core/TypeTag.h"

FollowAcceptedNotification::FollowAcceptedNotification(int recipientId, int actorId)
    : Notification(recipientId, actorId) {}

int FollowAcceptedNotification::typeTag() const { return TypeTag::FollowAcceptedNotification; }

std::string FollowAcceptedNotification::text(const std::string& actorName) const { return actorName + " accepted your follow request."; }

std::string FollowAcceptedNotification::tag() const { return "FOLLOW"; }

void FollowAcceptedNotification::open(NotificationOpener& opener) const { opener.openProfile(actorId()); }
