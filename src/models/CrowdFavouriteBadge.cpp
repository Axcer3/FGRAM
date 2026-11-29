#include "models/CrowdFavouriteBadge.h"

bool CrowdFavouriteBadge::earned(const BadgeStats& s) const { return s.likesReceived >= 25; }

using namespace std;

string CrowdFavouriteBadge::name(const BadgeStats&) const { return "Crowd Favourite"; }

string CrowdFavouriteBadge::description() const { return "Collect 25 likes on your posts."; }

unique_ptr<Badge> CrowdFavouriteBadge::clone() const { return make_unique<CrowdFavouriteBadge>(*this); }
