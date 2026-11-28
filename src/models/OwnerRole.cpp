#include "models/OwnerRole.h"

RoleType OwnerRole::type() const { return RoleType::Owner; }

std::string OwnerRole::name() const { return "Owner"; }

bool OwnerRole::canDeleteMessages() const { return true; }

bool OwnerRole::canPromote() const { return true; }

bool OwnerRole::canCloseGroup() const { return true; }

bool OwnerRole::canRemove(RoleType target) const { return target != RoleType::Owner; }
