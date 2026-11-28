#include "models/ShareMessage.h"

#include "core/TypeTag.h"

ShareMessage::ShareMessage(int senderId, int receiverId, int postId, const std::string& note)
    : Message(senderId, receiverId), postId_(postId), note_(note) {}

int ShareMessage::typeTag() const { return TypeTag::ShareMessage; }

void ShareMessage::layout(MessageCanvas& canvas) const {
    canvas.note("Shared a post");
    canvas.sharedPost(postId_);
    if (!note_.empty()) canvas.text(note_);
}

std::unique_ptr<Message> ShareMessage::clone() const { return std::make_unique<ShareMessage>(*this); }

void ShareMessage::writeExtra(BinaryWriter& out) const { out.writeInt(postId_).writeString(note_); }

void ShareMessage::readExtra(BinaryReader& in) {
    postId_ = in.readInt();
    note_ = in.readString();
}
