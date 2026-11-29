#include "models/FollowNotification.h"

#include "core/TypeTag.h"

using namespace std;
FollowNotification::FollowNotification(int recipientId, int actorId, bool request)
    : Notification(recipientId, actorId), request_(request) {}

int FollowNotification::typeTag() const { return TypeTag::FollowNotification; }

string FollowNotification::text(const string& actorName) const { return actorName + (request_ ? " requested to follow you." : " started following you."); }

string FollowNotification::tag() const { return request_ ? "REQUEST" : "FOLLOW"; }

void FollowNotification::open(NotificationOpener& opener) const { opener.openProfile(actorId()); }

void FollowNotification::writeExtra(BinaryWriter& out) const { out.writeBool(request_); }

void FollowNotification::readExtra(BinaryReader& in) {
    request_ = in.readBool();
}
