#include "models/StudyGroup.h"

#include "core/TypeTag.h"

StudyGroup::StudyGroup(const std::string& name, const std::string& course, int ownerId)
    : Group(name, ownerId), course_(course) {
    addId(ownerId);
}

int StudyGroup::typeTag() const { return TypeTag::StudyGroup; }

bool StudyGroup::removeMember(int userId) {
    for (auto it = moderators_.begin(); it != moderators_.end(); ++it) {
        if (*it == userId) {
            moderators_.erase(it);
            break;
        }
    }
    return removeId(userId);
}

RoleType StudyGroup::roleOf(int userId) const {
    if (userId == ownerId()) return RoleType::Owner;
    for (int id : moderators_) {
        if (id == userId) return RoleType::Moderator;
    }
    return RoleType::Member;
}

bool StudyGroup::setModerator(int userId, bool on) {
    if (!isMember(userId) || userId == ownerId()) return false;
    bool found = false;
    for (auto it = moderators_.begin(); it != moderators_.end(); ++it) {
        if (*it == userId) {
            found = true;
            if (!on) moderators_.erase(it);
            break;
        }
    }
    if (on) {
        if (found) return false;
        moderators_.push_back(userId);
    } else {
        if (!found) return false;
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