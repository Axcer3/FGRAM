#pragma once
#include <memory>
#include <string>
#include <vector>

#include "models/Badge.h"

// The list of every badge the app knows about, held polymorphically.
class BadgeCatalog {
public:
    static const std::vector<std::unique_ptr<Badge>>& all();
    static std::vector<std::string> earnedNames(const BadgeStats& stats);
};
