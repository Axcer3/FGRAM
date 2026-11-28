#include "models/MentionNotification.h"

#include "core/TypeTag.h"

MentionNotification::MentionNotification(int recipientId, int actorId, int postId)
    : Notification(recipientId, actorId), postId_(postId) {}

int MentionNotification::typeTag() const { return TypeTag::MentionNotification; }

std::string MentionNotification::text(const std::string& actorName) const { return actorName + " mentioned you in a post."; }

std::string MentionNotification::tag() const { return "MENTION"; }

void MentionNotification::open(NotificationOpener& opener) const { opener.openPost(postId_); }

void MentionNotification::writeExtra(BinaryWriter& out) const { out.writeInt(postId_); }

void MentionNotification::readExtra(BinaryReader& in) {
    postId_ = in.readInt();
}
