#include "core/BrightnessFilter.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

BrightnessFilter::BrightnessFilter(int strength) : Filter(strength) {}

std::string BrightnessFilter::name() const { return "Brightness"; }

char BrightnessFilter::code() const { return 'b'; }

std::unique_ptr<Filter> BrightnessFilter::clone() const { return std::make_unique<BrightnessFilter>(*this); }

int BrightnessFilter::minStrength() const { return -100; }

int BrightnessFilter::defaultStrength() const { return 30; }

void BrightnessFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    float shift = amount() * 255.f;  // +100 % = white, -100 % = black
    std::uint8_t* p = pic.data();
    for (std::size_t i = 0; i < pic.byteSize(); i += 4)
        for (int c = 0; c < 3; ++c) p[i + c] = clamp8(p[i + c] + shift);
}
