#include "models/Story.h"

#include <algorithm>

#include "core/TypeTag.h"

Story::Story(int authorId, const std::string& image, const std::string& caption)
    : StoryItem(authorId), image_(image), caption_(caption), createdAt_(Time::now()) {}

int Story::typeTag() const { return TypeTag::Story; }

bool Story::isActive(const Time& now) const { return (now - createdAt_) < kLifetimeSeconds; }

bool Story::seenBy(int userId) const {
    return std::find(viewers_.begin(), viewers_.end(), userId) != viewers_.end();
}

bool Story::markViewed(int userId) {
    if (userId == authorId() || seenBy(userId)) return false;
    viewers_.push_back(userId);
    return true;
}

void Story::writeExtra(BinaryWriter& out) const {
    out.writeString(image_).writeString(caption_).writeTime(createdAt_).writeInts(viewers_);
}

void Story::readExtra(BinaryReader& in) {
    image_ = in.readString();
    caption_ = in.readString();
    createdAt_ = in.readTime();
    viewers_ = in.readInts();
}
