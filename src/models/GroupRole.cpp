#include "models/GroupRole.h"

#include "models/MemberRole.h"
#include "models/ModeratorRole.h"
#include "models/OwnerRole.h"

const GroupRole& GroupRole::of(RoleType t) {
    static const MemberRole member;
    static const ModeratorRole moderator;
    static const OwnerRole owner;
    switch (t) {
        case RoleType::Owner: return owner;
        case RoleType::Moderator: return moderator;
        default: return member;
    }
}
