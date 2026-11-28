#include "models/NoticeNotification.h"

#include "core/TypeTag.h"

NoticeNotification::NoticeNotification(int recipientId, int actorId, int postId, const std::string& title)
    : Notification(recipientId, actorId), postId_(postId), title_(title) {}

int NoticeNotification::typeTag() const { return TypeTag::NoticeNotification; }

std::string NoticeNotification::text(const std::string& actorName) const { return actorName + " posted a notice: " + title_; }

std::string NoticeNotification::tag() const { return "NOTICE"; }

void NoticeNotification::open(NotificationOpener& opener) const { opener.openPost(postId_); }

void NoticeNotification::writeExtra(BinaryWriter& out) const { out.writeInt(postId_).writeString(title_); }

void NoticeNotification::readExtra(BinaryReader& in) {
    postId_ = in.readInt();
    title_ = in.readString();
}
