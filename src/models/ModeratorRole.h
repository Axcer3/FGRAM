#pragma once
#include <string>
#include "models/GroupRole.h"

class ModeratorRole : public GroupRole {
public:
    RoleType type() const override;
    std::string name() const override;
    bool canDeleteMessages() const override;
    bool canRemove(RoleType target) const override;
};
    