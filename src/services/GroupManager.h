#pragma once
#include <string>
#include <vector>

#include "core/Result.h"
#include "models/SocietyMembers.h"
#include "models/StudyGroup.h"
#include "services/AccountDataOwner.h"

class Services;

// Owns groups.dat for study groups (X6) and society memberships (X5). Saved collections (P8)
// live in the same file but are handled by CollectionManager. Every change is checked here,
// so a screen only submits and shows the Result.
class GroupManager : public AccountDataOwner {
public:
    explicit GroupManager(Services& s) : s_(s) {}

    // --- study groups (X6) -------------------------------------------------------
    Result create(const std::string& name, const std::string& course, int ownerId);
    Result join(int groupId, int userId);
    Result leave(int groupId, int userId);
    Result post(int groupId, int userId, const std::string& text);

    // Role-based actions: each checks what the acting person's role allows.
    Result setModerator(int groupId, int actorId, int targetId, bool on);   // Owner only
    Result removeMember(int groupId, int actorId, int targetId);            // Owner, or Moderator for plain members
    Result deleteMessage(int groupId, int actorId, std::size_t index);      // Owner or Moderator

    StudyGroup* find(int id) const;
    std::vector<StudyGroup*> all() const;
    std::vector<StudyGroup*> forUser(int userId) const;

    // --- societies (X5) ------------------------------------------------------------
    const SocietyMembers* societyMembers(int societyId) const;   // nullptr: no members yet
    int memberCount(int societyId) const;
    bool isSocietyMember(int societyId, int userId) const;
    Result joinSociety(int societyId, int userId);
    Result leaveSociety(int societyId, int userId);
    Result setCommittee(int societyId, int actorId, int targetId, bool on);  // president only
    Result assignPresident(int societyId, int actorId, int targetId);       // president (or the society itself)
    std::vector<int> societiesOf(int userId) const;

    void removeAllFor(int userId) override;  // leaves every group; groups and records the user owned are deleted
    void save();

private:
    SocietyMembers& membersOf(int societyId);   // creates the record on first use
    Services& s_;
};
