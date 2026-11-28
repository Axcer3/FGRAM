#pragma once
#include <string>
#include <utility>
#include <vector>

#include "models/Group.h"
#include "models/SocietyRole.h"

// X5: the members of one Society account, recorded in groups.dat. The society holds member
// Ids, not member copies (aggregation); the owner Id is the society's own account Id.
// Committee and president roles live here too, so one record answers every membership question.
class SocietyMembers : public Group {
public:
    SocietyMembers() = default;
    explicit SocietyMembers(int societyId);

    int typeTag() const override;
    std::string kindName() const override { return "Society members"; }
    SocietyMembers* asSocietyMembers() override { return this; }
    int societyId() const { return ownerId(); }

    bool join(int memberId);
    bool leave(int memberId);           // false for the president: hand the role on first
    bool isMember(int memberId) const;
    int memberCount() const;
    const std::vector<int>& memberIds() const;

    SocietyRole roleOf(int userId) const;
    bool setRole(int userId, SocietyRole role);
    bool isCommittee(int userId) const;
    bool isPresident(int userId) const;
    bool assignPresident(int userId);
    bool removeRole(int userId);
    bool canManageSociety(int userId) const;
    bool canManageMembers(int userId) const;
    bool canCreateSocietyPosts(int userId) const;
    bool canManageSocietyEvents(int userId) const;
    int committeeCount() const;
    std::vector<int> committeeMemberIds() const;
    int presidentId() const;
    std::string roleName(int userId) const;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::vector<std::pair<int, SocietyRole>> roles_;
};
