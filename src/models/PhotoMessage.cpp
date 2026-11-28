#include "models/PhotoMessage.h"

#include "core/TypeTag.h"

PhotoMessage::PhotoMessage(int senderId, int receiverId, const std::string& image, const std::string& caption)
    : Message(senderId, receiverId), image_(image), caption_(caption) {}

int PhotoMessage::typeTag() const { return TypeTag::PhotoMessage; }

void PhotoMessage::layout(MessageCanvas& canvas) const {
    canvas.picture(image_);
    if (!caption_.empty()) canvas.text(caption_);
}

std::unique_ptr<Message> PhotoMessage::clone() const { return std::make_unique<PhotoMessage>(*this); }

void PhotoMessage::writeExtra(BinaryWriter& out) const { out.writeString(image_).writeString(caption_); }

void PhotoMessage::readExtra(BinaryReader& in) {
    image_ = in.readString();
    caption_ = in.readString();
}
