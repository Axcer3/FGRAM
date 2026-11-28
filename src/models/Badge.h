#pragma once
#include <memory>
#include <string>
#include <vector>

#include "models/BadgeStats.h"

// Abstract achievement. Each derived badge owns its own "earned" rule, so adding a
// new achievement means adding a class, never editing a chain of if-statements.
class Badge {
public:
    virtual ~Badge() = default;
    virtual bool earned(const BadgeStats& stats) const = 0;
    virtual std::string name(const BadgeStats& stats) const = 0;   // may mention a count ("5-day streak")
    virtual std::string description() const = 0;                   // how to earn it
    virtual std::unique_ptr<Badge> clone() const = 0;
};

