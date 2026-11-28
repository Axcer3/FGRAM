#include "core/Filter.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

std::uint8_t Filter::clamp8(float v) {
    return static_cast<std::uint8_t>(v < 0.f ? 0.f : (v > 255.f ? 255.f : v + 0.5f));
}

float Filter::lerp(float a, float b, float t) { return a + (b - a) * t; }

Filter& Filter::setStrength(int s) {
    strength_ = std::clamp(s, minStrength(), maxStrength());
    return *this;
}
