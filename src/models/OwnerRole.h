#pragma once
#include <string>
#include "models/GroupRole.h"

class OwnerRole : public GroupRole {
public:
    RoleType type() const override;
    std::string name() const override;
    bool canDeleteMessages() const override;
    bool canPromote() const override;
    bool canCloseGroup() const override;
    bool canRemove(RoleType target) const override;
};
    