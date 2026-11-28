#include "models/StoryReplyMessage.h"

#include "core/TypeTag.h"

StoryReplyMessage::StoryReplyMessage(int senderId, int receiverId, int storyId, const std::string& storyImage,
                                     const std::string& body)
    : Message(senderId, receiverId), storyId_(storyId), storyImage_(storyImage), body_(body) {}

int StoryReplyMessage::typeTag() const { return TypeTag::StoryReplyMessage; }

void StoryReplyMessage::layout(MessageCanvas& canvas) const {
    canvas.note("Replied to a story");
    canvas.picture(storyImage_);
    canvas.text(body_);
}

std::unique_ptr<Message> StoryReplyMessage::clone() const { return std::make_unique<StoryReplyMessage>(*this); }

void StoryReplyMessage::writeExtra(BinaryWriter& out) const {
    out.writeInt(storyId_).writeString(storyImage_).writeString(body_);
}

void StoryReplyMessage::readExtra(BinaryReader& in) {
    storyId_ = in.readInt();
    storyImage_ = in.readString();
    body_ = in.readString();
}
