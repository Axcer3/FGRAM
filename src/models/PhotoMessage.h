#pragma once
#include "models/Message.h"

using namespace std;
// A picture sent in a chat, with an optional caption (M2). The picture is a name from the
// ImageStore, never a pixel buffer.
class PhotoMessage : public Message {
public:
    PhotoMessage() = default;
    PhotoMessage(int senderId, int receiverId, const string& image, const string& caption);

    void layout(MessageCanvas& canvas) const override;
    string summary() const override { return caption_.empty() ? "Sent a photo" : "Photo: " + caption_; }
    string kindName() const override { return "Photo"; }
    unique_ptr<Message> clone() const override;
    bool usesImage(const string& path) const override { return image_ == path; }
    const string& image() const { return image_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    string image_;
    string caption_;
};
