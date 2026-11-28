#pragma once
#include <memory>
#include <string>
#include <vector>
#include "core/Picture.h"
#include "core/Filter.h"

class ContrastFilter : public Filter {
public:
    explicit ContrastFilter(int strength = 40);
    void operator()(Picture& pic) const override;
    std::string name() const override;
    char code() const override;
    std::unique_ptr<Filter> clone() const override;
    int minStrength() const override;
    int defaultStrength() const override;
};
    