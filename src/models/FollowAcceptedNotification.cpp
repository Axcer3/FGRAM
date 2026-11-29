#include "models/FollowAcceptedNotification.h"

#include "core/TypeTag.h"

using namespace std;
FollowAcceptedNotification::FollowAcceptedNotification(int recipientId, int actorId)
    : Notification(recipientId, actorId) {}

int FollowAcceptedNotification::typeTag() const { return TypeTag::FollowAcceptedNotification; }

string FollowAcceptedNotification::text(const string& actorName) const { return actorName + " accepted your follow request."; }

string FollowAcceptedNotification::tag() const { return "FOLLOW"; }

void FollowAcceptedNotification::open(NotificationOpener& opener) const { opener.openProfile(actorId()); }
