#include "core/ContrastFilter.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

ContrastFilter::ContrastFilter(int strength) : Filter(strength) {}

std::string ContrastFilter::name() const { return "Contrast"; }

char ContrastFilter::code() const { return 'c'; }

std::unique_ptr<Filter> ContrastFilter::clone() const { return std::make_unique<ContrastFilter>(*this); }

int ContrastFilter::minStrength() const { return -100; }

int ContrastFilter::defaultStrength() const { return 40; }

void ContrastFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    // factor: -100 % -> 0 (flat grey), 0 % -> 1 (unchanged), +100 % -> 3
    float a = amount();
    float factor = a >= 0.f ? 1.f + 2.f * a : 1.f + a;
    std::uint8_t* p = pic.data();
    for (std::size_t i = 0; i < pic.byteSize(); i += 4)
        for (int c = 0; c < 3; ++c) p[i + c] = clamp8((p[i + c] - 128.f) * factor + 128.f);
}
