#include "models/SocietyMembers.h"

#include <algorithm>

#include "core/TypeTag.h"

SocietyMembers::SocietyMembers(int societyId) : Group("members", societyId) {}

int SocietyMembers::typeTag() const { return TypeTag::SocietyMembers; }

void SocietyMembers::writeExtra(BinaryWriter& out) const {
    out.writeInt(static_cast<int>(roles_.size()));
    for (const auto& entry : roles_) out.writeInt(entry.first).writeInt(static_cast<int>(entry.second));
}

void SocietyMembers::readExtra(BinaryReader& in) {
    roles_.clear();
    int n = in.readInt();
    for (int i = 0; i < n && in.good(); ++i) {
        int userId = in.readInt();
        roles_.push_back({userId, static_cast<SocietyRole>(in.readInt())});
    }
}

// ---------------- Membership ----------------

bool SocietyMembers::join(int memberId) {
    return addId(memberId);
}

bool SocietyMembers::leave(int memberId) {
    // A president must transfer the role before leaving.
    if (!isMember(memberId) || isPresident(memberId))
        return false;

    removeId(memberId);

    // Remove the user's stored role.
    roles_.erase(
        std::remove_if(
            roles_.begin(),
            roles_.end(),
            [memberId](const auto& entry) {
                return entry.first == memberId;
            }
        ),
        roles_.end()
    );

    return true;
}

bool SocietyMembers::isMember(int memberId) const {
    return contains(memberId);
}

int SocietyMembers::memberCount() const {
    return static_cast<int>(size());
}

const std::vector<int>& SocietyMembers::memberIds() const {
    return ids();
}

// ---------------- Role management ----------------

SocietyRole SocietyMembers::roleOf(int userId) const {
    for (const auto& entry : roles_) {
        if (entry.first == userId)
            return entry.second;
    }

    return SocietyRole::Member;
}

bool SocietyMembers::setRole(
    int userId,
    SocietyRole role
) {
    if (!isMember(userId))
        return false;

    if (role != SocietyRole::Member &&
        role != SocietyRole::Committee &&
        role != SocietyRole::President) {
        return false;
    }

    // Ensure only one president exists.
    if (role == SocietyRole::President) {
        for (auto& entry : roles_) {
            if (entry.second == SocietyRole::President &&
                entry.first != userId) {
                entry.second = SocietyRole::Member;
            }
        }
    }

    // Update existing role.
    for (auto& entry : roles_) {
        if (entry.first == userId) {
            entry.second = role;
            return true;
        }
    }

    // Store new role.
    roles_.push_back({userId, role});
    return true;
}

bool SocietyMembers::isCommittee(int userId) const {
    const SocietyRole role = roleOf(userId);

    return role == SocietyRole::Committee ||
           role == SocietyRole::President;
}

bool SocietyMembers::isPresident(int userId) const {
    return roleOf(userId) == SocietyRole::President;
}

bool SocietyMembers::assignPresident(int userId) {
    if (!isMember(userId))
        return false;

    return setRole(userId, SocietyRole::President);
}

bool SocietyMembers::removeRole(int userId) {
    for (auto& entry : roles_) {
        if (entry.first == userId) {
            // President cannot be demoted using this action.
            if (entry.second == SocietyRole::President)
                return false;

            entry.second = SocietyRole::Member;
            return true;
        }
    }

    return false;
}

// ---------------- Permissions ----------------

bool SocietyMembers::canManageSociety(int userId) const {
    return isPresident(userId);
}

bool SocietyMembers::canManageMembers(int userId) const {
    return isPresident(userId);
}

bool SocietyMembers::canCreateSocietyPosts(int userId) const {
    return isCommittee(userId);
}

bool SocietyMembers::canManageSocietyEvents(int userId) const {
    return isCommittee(userId);
}

// ---------------- Committee helpers ----------------

int SocietyMembers::committeeCount() const {
    int count = 0;

    for (const auto& entry : roles_) {
        if (entry.second == SocietyRole::Committee ||
            entry.second == SocietyRole::President) {
            ++count;
        }
    }

    return count;
}

std::vector<int>
SocietyMembers::committeeMemberIds() const {
    std::vector<int> result;

    for (const auto& entry : roles_) {
        if (entry.second == SocietyRole::Committee ||
            entry.second == SocietyRole::President) {
            result.push_back(entry.first);
        }
    }

    return result;
}

int SocietyMembers::presidentId() const {
    for (const auto& entry : roles_) {
        if (entry.second == SocietyRole::President)
            return entry.first;
    }

    return -1;
}

std::string SocietyMembers::roleName(int userId) const {
    switch (roleOf(userId)) {
    case SocietyRole::President:
        return "President";

    case SocietyRole::Committee:
        return "Committee";

    case SocietyRole::Member:
    default:
        return "Member";
    }
}
