#pragma once

#include <string>
#include <vector>

#include "core/Result.h"
#include "models/SocietyMembers.h"
#include "models/StudyGroup.h"
#include "services/AccountDataOwner.h"

using namespace std;

class Services;

class GroupManager : public AccountDataOwner {
public:
    explicit GroupManager(Services& s) : s_(s) {}

    Result create(const string& name, const string& course, int ownerId);
    Result join(int groupId, int userId);
    Result leave(int groupId, int userId);
    Result post(int groupId, int userId, const string& text);
    Result setModerator(int groupId, int actorId, int targetId, bool on);
    Result removeMember(int groupId, int actorId, int targetId);
    Result deleteMessage(int groupId, int actorId, size_t index);

    StudyGroup* find(int id) const;
    vector<StudyGroup*> all() const;
    vector<StudyGroup*> forUser(int userId) const;

    const SocietyMembers* societyMembers(int societyId) const;
    int memberCount(int societyId) const;
    bool isSocietyMember(int societyId, int userId) const;
    Result joinSociety(int societyId, int userId);
    Result leaveSociety(int societyId, int userId);
    Result setCommittee(int societyId, int actorId, int targetId, bool on);
    Result assignPresident(int societyId, int actorId, int targetId);
    vector<int> societiesOf(int userId) const;

    void removeAllFor(int userId) override;
    void save();

private:
    SocietyMembers& membersOf(int societyId);
    Services& s_;
};   