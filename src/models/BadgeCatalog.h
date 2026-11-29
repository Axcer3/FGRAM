#pragma once
#include <memory>
#include <string>
#include <vector>

#include "models/Badge.h"
using namespace std;
// The list of every badge the app knows about, held polymorphically.
class BadgeCatalog {
public:
    static const vector<unique_ptr<Badge>>& all();
    static vector<string> earnedNames(const BadgeStats& stats);
};
