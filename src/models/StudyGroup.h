#pragma once
#include <string>
#include <vector>

#include "models/Group.h"
#include "models/GroupRole.h"

// A study group (X6): a private group with its own feed (the board), an owner and members.
// Each member holds a role (Owner, Moderator or Member) and the role decides what they may
// do, so the board never asks who the user is - only what their role allows.
class StudyGroup : public Group {
public:
    StudyGroup() = default;
    StudyGroup(const std::string& name, const std::string& course, int ownerId);

    int typeTag() const override;
    std::string kindName() const override { return "Study group"; }
    StudyGroup* asStudyGroup() override { return this; }

    const std::string& course() const { return course_; }
    const std::vector<int>& members() const { return ids(); }
    const std::vector<std::string>& board() const { return board_; }
    const std::vector<int>& moderators() const { return moderators_; }

    // --- roles -----------------------------------------------------------------
    RoleType roleOf(int userId) const;                     // Member for anyone who is not Owner/Moderator
    const GroupRole& permissionsOf(int userId) const { return GroupRole::of(roleOf(userId)); }
    bool setModerator(int userId, bool on);                // false when the person is not a plain member
    bool deleteBoardMessage(std::size_t index);

    bool addMember(int userId) { return addId(userId); }   // false if already a member
    bool removeMember(int userId);
    bool isMember(int userId) const { return contains(userId); }
    void postToBoard(const std::string& authorName, const std::string& text);

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string course_;
    std::vector<std::string> board_;
    std::vector<int> moderators_;
};
