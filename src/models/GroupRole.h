#pragma once
#include <string>

using namespace std;
enum class RoleType { Member, Moderator, Owner };   // ordered by rank

// What a person may do in a study group depends on the role they hold. Each role is a class
// that answers the permission questions for itself, so the rules live in one place and the
// rest of the program only ever asks "may this role do X?".
class GroupRole {
public:
    virtual ~GroupRole() = default;
    virtual RoleType type() const = 0;
    virtual string name() const = 0;
    virtual bool canPost() const { return true; }
    virtual bool canDeleteMessages() const { return false; }
    virtual bool canPromote() const { return false; }          // make a Member a Moderator (and back)
    virtual bool canCloseGroup() const { return false; }
    // May this role remove a person who holds `target`? Nobody can remove an Owner.
    virtual bool canRemove(RoleType /*target*/) const { return false; }

    static const GroupRole& of(RoleType t);   // the shared instance for a role
};

