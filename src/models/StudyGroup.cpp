#include "models/StudyGroup.h"

#include <algorithm>

#include "core/TypeTag.h"

StudyGroup::StudyGroup(const std::string& name, const std::string& course, int ownerId)
    : Group(name, ownerId), course_(course) {
    addId(ownerId);
}

int StudyGroup::typeTag() const { return TypeTag::StudyGroup; }

bool StudyGroup::removeMember(int userId) {
    moderators_.erase(std::remove(moderators_.begin(), moderators_.end(), userId), moderators_.end());
    return removeId(userId);
}

RoleType StudyGroup::roleOf(int userId) const {
    if (userId == ownerId()) return RoleType::Owner;
    if (std::find(moderators_.begin(), moderators_.end(), userId) != moderators_.end()) return RoleType::Moderator;
    return RoleType::Member;
}

bool StudyGroup::setModerator(int userId, bool on) {
    if (!isMember(userId) || userId == ownerId()) return false;
    auto it = std::find(moderators_.begin(), moderators_.end(), userId);
    if (on) {
        if (it != moderators_.end()) return false;
        moderators_.push_back(userId);
    } else {
        if (it == moderators_.end()) return false;
        moderators_.erase(it);
    }
    return true;
}

bool StudyGroup::deleteBoardMessage(std::size_t index) {
    if (index >= board_.size()) return false;
    board_.erase(board_.begin() + static_cast<long>(index));
    return true;
}

void StudyGroup::postToBoard(const std::string& authorName, const std::string& text) {
    board_.push_back(authorName + ": " + text);
    if (board_.size() > 100) board_.erase(board_.begin());
}

void StudyGroup::writeExtra(BinaryWriter& out) const {
    out.writeString(course_).writeStrings(board_).writeInts(moderators_);
}

void StudyGroup::readExtra(BinaryReader& in) {
    course_ = in.readString();
    board_ = in.readStrings();
    moderators_ = in.readInts();
}
