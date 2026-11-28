#pragma once
#include "models/Message.h"

// A plain text bubble.
class TextMessage : public Message {
public:
    TextMessage() = default;
    TextMessage(int senderId, int receiverId, const std::string& body);

    void layout(MessageCanvas& canvas) const override;
    std::string summary() const override { return body_; }
    std::string kindName() const override { return "Text"; }
    std::unique_ptr<Message> clone() const override;
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string body_;
};
