#include "models/MemberRole.h"

RoleType MemberRole::type() const { return RoleType::Member; }

std::string MemberRole::name() const { return "Member"; }
