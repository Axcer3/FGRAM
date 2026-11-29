#include "models/LikeNotification.h"

#include "core/TypeTag.h"

using namespace std;
LikeNotification::LikeNotification(int recipientId, int actorId, int postId)
    : Notification(recipientId, actorId), postId_(postId) {}

int LikeNotification::typeTag() const { return TypeTag::LikeNotification; }

string LikeNotification::text(const string& actorName) const { return actorName + " liked your post."; }

string LikeNotification::tag() const { return "LIKE"; }

void LikeNotification::open(NotificationOpener& opener) const { opener.openPost(postId_); }

bool LikeNotification::sameAs(const Notification& other) const {
    return !other.read() && other.tag() == tag() && other.actorId() == actorId() && other.postId() == postId_ &&
           other.recipientId() == recipientId();
}

void LikeNotification::writeExtra(BinaryWriter& out) const { out.writeInt(postId_); }

void LikeNotification::readExtra(BinaryReader& in) {
    postId_ = in.readInt();
}
