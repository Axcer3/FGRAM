#pragma once
#include <memory>
#include <string>
#include <vector>
#include "models/Badge.h"

class StreakBadge : public Badge {
public:
    explicit StreakBadge(int days = 3);
    bool earned(const BadgeStats& s) const override;
    std::string name(const BadgeStats& s) const override;
    std::string description() const override;
    std::unique_ptr<Badge> clone() const override;
private:
    int days_;
};
    