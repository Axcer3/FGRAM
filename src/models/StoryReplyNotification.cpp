#include "models/StoryReplyNotification.h"

#include "core/TypeTag.h"

StoryReplyNotification::StoryReplyNotification(int recipientId, int actorId, int storyId)
    : Notification(recipientId, actorId), storyId_(storyId) {}

int StoryReplyNotification::typeTag() const { return TypeTag::StoryReplyNotification; }

std::string StoryReplyNotification::text(const std::string& actorName) const { return actorName + " replied to your story."; }

std::string StoryReplyNotification::tag() const { return "STORY"; }

void StoryReplyNotification::open(NotificationOpener& opener) const { opener.openChat(actorId()); }

void StoryReplyNotification::writeExtra(BinaryWriter& out) const { out.writeInt(storyId_); }

void StoryReplyNotification::readExtra(BinaryReader& in) {
    storyId_ = in.readInt();
}
