#include "models/StreakBadge.h"

StreakBadge::StreakBadge(int days) : days_(days) {}

bool StreakBadge::earned(const BadgeStats& s) const { return s.streakDays >= days_; }

std::string StreakBadge::name(const BadgeStats& s) const { return std::to_string(s.streakDays) + "-day streak"; }

std::string StreakBadge::description() const { return "Post on " + std::to_string(days_) + " days in a row."; }

std::unique_ptr<Badge> StreakBadge::clone() const { return std::make_unique<StreakBadge>(*this); }
