#include "models/CommentNotification.h"

#include "core/TypeTag.h"

CommentNotification::CommentNotification(int recipientId, int actorId, int postId, const std::string& snippet, bool reply)
    : Notification(recipientId, actorId), postId_(postId), snippet_(snippet), reply_(reply) {}

int CommentNotification::typeTag() const { return TypeTag::CommentNotification; }

std::string CommentNotification::text(const std::string& actorName) const { return actorName + (reply_ ? " replied to your comment: " : " commented: ") + snippet_; }

std::string CommentNotification::tag() const { return "COMMENT"; }

void CommentNotification::open(NotificationOpener& opener) const { opener.openPost(postId_); }

void CommentNotification::writeExtra(BinaryWriter& out) const { out.writeInt(postId_).writeString(snippet_).writeBool(reply_); }

void CommentNotification::readExtra(BinaryReader& in) {
    postId_ = in.readInt();
    snippet_ = in.readString();
    reply_ = in.readBool();
}
