#include "core/TintFilter.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

TintFilter::TintFilter(int strength) : Filter(strength) {}

std::string TintFilter::name() const { return "Tint"; }

char TintFilter::code() const { return 't'; }

std::unique_ptr<Filter> TintFilter::clone() const { return std::make_unique<TintFilter>(*this); }

int TintFilter::minStrength() const { return -100; }

int TintFilter::defaultStrength() const { return 50; }

void TintFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    float a = std::clamp(amount(), -1.f, 1.f);
    std::uint8_t* p = pic.data();
    for (std::size_t i = 0; i < pic.byteSize(); i += 4) {
        // warm: lift red, lower blue; cool: the opposite
        p[i] = clamp8(p[i] + 40.f * a);
        p[i + 1] = clamp8(p[i + 1] + 8.f * a);
        p[i + 2] = clamp8(p[i + 2] - 45.f * a);
    }
}
