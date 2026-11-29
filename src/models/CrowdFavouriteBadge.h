#pragma once
#include <memory>
#include <string>
#include <vector>
#include "models/Badge.h"

using namespace std;
class CrowdFavouriteBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override;
    string name(const BadgeStats&) const override;
    string description() const override;
    unique_ptr<Badge> clone() const override;
};
    