#pragma once
#include <memory>
#include <string>
#include <vector>
#include "models/Badge.h"

class CrowdFavouriteBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override;
    std::string name(const BadgeStats&) const override;
    std::string description() const override;
    std::unique_ptr<Badge> clone() const override;
};
    