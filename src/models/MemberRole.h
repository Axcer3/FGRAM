#pragma once
#include <string>
#include "models/GroupRole.h"

class MemberRole : public GroupRole {
public:
    RoleType type() const override;
    std::string name() const override;
};
    