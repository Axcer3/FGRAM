#include "models/BadgeCatalog.h"

#include "models/CampusVoiceBadge.h"
#include "models/CrowdFavouriteBadge.h"
#include "models/FirstPostBadge.h"
#include "models/PopularBadge.h"
#include "models/StreakBadge.h"

using namespace std;
const vector<unique_ptr<Badge>>& BadgeCatalog::all() {
    static const vector<unique_ptr<Badge>> list = [] {
        vector<unique_ptr<Badge>> v;
        v.push_back(make_unique<FirstPostBadge>());
        v.push_back(make_unique<CampusVoiceBadge>());
        v.push_back(make_unique<PopularBadge>());
        v.push_back(make_unique<CrowdFavouriteBadge>());
        v.push_back(make_unique<StreakBadge>(3));
        return v;
    }();
    return list;
}

vector<string> BadgeCatalog::earnedNames(const BadgeStats& stats) {
    vector<string> out;
    for (const auto& b : all())
        if (b->earned(stats)) out.push_back(b->name(stats));
    return out;
}
