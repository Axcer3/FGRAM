#include "models/PopularBadge.h"

bool PopularBadge::earned(const BadgeStats& s) const { return s.followers >= 10; }

std::string PopularBadge::name(const BadgeStats&) const { return "Popular"; }

std::string PopularBadge::description() const { return "Reach 10 followers."; }

std::unique_ptr<Badge> PopularBadge::clone() const { return std::make_unique<PopularBadge>(*this); }
