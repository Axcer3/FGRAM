#include "models/FirstPostBadge.h"

using namespace std;
bool FirstPostBadge::earned(const BadgeStats& s) const { return s.posts >= 1; }

string FirstPostBadge::name(const BadgeStats&) const { return "First Post"; }

string FirstPostBadge::description() const { return "Share your first post."; }

unique_ptr<Badge> FirstPostBadge::clone() const { return make_unique<FirstPostBadge>(*this); }
