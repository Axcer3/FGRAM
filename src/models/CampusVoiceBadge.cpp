#include "models/CampusVoiceBadge.h"

using namespace std;
bool CampusVoiceBadge::earned(const BadgeStats& s) const { return s.posts >= 10; }

string CampusVoiceBadge::name(const BadgeStats&) const { return "Campus Voice"; }

string CampusVoiceBadge::description() const { return "Share 10 posts."; }

unique_ptr<Badge> CampusVoiceBadge::clone() const { return make_unique<CampusVoiceBadge>(*this); }
