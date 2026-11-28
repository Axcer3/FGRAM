#include "models/FirstPostBadge.h"

bool FirstPostBadge::earned(const BadgeStats& s) const { return s.posts >= 1; }

std::string FirstPostBadge::name(const BadgeStats&) const { return "First Post"; }

std::string FirstPostBadge::description() const { return "Share your first post."; }

std::unique_ptr<Badge> FirstPostBadge::clone() const { return std::make_unique<FirstPostBadge>(*this); }
