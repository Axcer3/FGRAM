#include "models/ShareNotification.h"

#include "core/TypeTag.h"

ShareNotification::ShareNotification(int recipientId, int actorId, int postId)
    : Notification(recipientId, actorId), postId_(postId) {}

int ShareNotification::typeTag() const { return TypeTag::ShareNotification; }

std::string ShareNotification::text(const std::string& actorName) const { return actorName + " shared a post with you."; }

std::string ShareNotification::tag() const { return "SHARE"; }

void ShareNotification::open(NotificationOpener& opener) const { opener.openChat(actorId()); }

void ShareNotification::writeExtra(BinaryWriter& out) const { out.writeInt(postId_); }

void ShareNotification::readExtra(BinaryReader& in) {
    postId_ = in.readInt();
}
