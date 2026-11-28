#pragma once
#include "models/Message.h"

// A picture sent in a chat, with an optional caption (M2). The picture is a name from the
// ImageStore, never a pixel buffer.
class PhotoMessage : public Message {
public:
    PhotoMessage() = default;
    PhotoMessage(int senderId, int receiverId, const std::string& image, const std::string& caption);

    void layout(MessageCanvas& canvas) const override;
    std::string summary() const override { return caption_.empty() ? "Sent a photo" : "Photo: " + caption_; }
    std::string kindName() const override { return "Photo"; }
    std::unique_ptr<Message> clone() const override;
    bool usesImage(const std::string& path) const override { return image_ == path; }
    const std::string& image() const { return image_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string image_;
    std::string caption_;
};
