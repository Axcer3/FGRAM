#include "models/TextMessage.h"

#include "core/TypeTag.h"

TextMessage::TextMessage(int senderId, int receiverId, const std::string& body)
    : Message(senderId, receiverId), body_(body) {}

int TextMessage::typeTag() const { return TypeTag::TextMessage; }

void TextMessage::layout(MessageCanvas& canvas) const { canvas.text(body_); }

std::unique_ptr<Message> TextMessage::clone() const { return std::make_unique<TextMessage>(*this); }

void TextMessage::writeExtra(BinaryWriter& out) const { out.writeString(body_); }

void TextMessage::readExtra(BinaryReader& in) { body_ = in.readString(); }
