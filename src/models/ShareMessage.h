#pragma once
#include "models/Message.h"

// I4: a post shared into a chat, with an optional note. It is one more kind of message and
// draws itself as a preview card; clicking the card opens the post.
class ShareMessage : public Message {
public:
    ShareMessage() = default;
    ShareMessage(int senderId, int receiverId, int postId, const std::string& note);

    void layout(MessageCanvas& canvas) const override;
    std::string summary() const override { return note_.empty() ? "Shared a post" : "Shared a post: " + note_; }
    std::string kindName() const override { return "Shared post"; }
    std::unique_ptr<Message> clone() const override;
    int sharedPostId() const override { return postId_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int postId_ = 0;
    std::string note_;
};
