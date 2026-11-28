#include "models/ModeratorRole.h"

RoleType ModeratorRole::type() const { return RoleType::Moderator; }

std::string ModeratorRole::name() const { return "Moderator"; }

bool ModeratorRole::canDeleteMessages() const { return true; }

bool ModeratorRole::canRemove(RoleType target) const { return target == RoleType::Member; }
