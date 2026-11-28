#include "models/CampusVoiceBadge.h"

bool CampusVoiceBadge::earned(const BadgeStats& s) const { return s.posts >= 10; }

std::string CampusVoiceBadge::name(const BadgeStats&) const { return "Campus Voice"; }

std::string CampusVoiceBadge::description() const { return "Share 10 posts."; }

std::unique_ptr<Badge> CampusVoiceBadge::clone() const { return std::make_unique<CampusVoiceBadge>(*this); }
