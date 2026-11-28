#pragma once
#include "models/Message.h"

// S4: a reply to someone's story. One more kind of message, delivered through the same chat
// manager; it shows a small copy-free reference to the story picture above the reply.
class StoryReplyMessage : public Message {
public:
    StoryReplyMessage() = default;
    StoryReplyMessage(int senderId, int receiverId, int storyId, const std::string& storyImage, const std::string& body);

    void layout(MessageCanvas& canvas) const override;
    std::string summary() const override { return "Replied to a story: " + body_; }
    std::string kindName() const override { return "Story reply"; }
    std::unique_ptr<Message> clone() const override;
    int storyId() const { return storyId_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int storyId_ = 0;
    std::string storyImage_;   // the story's picture name, so the reply still shows after the story expires
    std::string body_;
};
