#include "core/GrayscaleFilter.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

GrayscaleFilter::GrayscaleFilter(int strength) : Filter(strength) {}

std::string GrayscaleFilter::name() const { return "Grayscale"; }

char GrayscaleFilter::code() const { return 'g'; }

std::unique_ptr<Filter> GrayscaleFilter::clone() const { return std::make_unique<GrayscaleFilter>(*this); }

void GrayscaleFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    float t = std::clamp(amount(), 0.f, 1.f);
    std::uint8_t* p = pic.data();
    for (std::size_t i = 0; i < pic.byteSize(); i += 4) {
        float g = 0.299f * p[i] + 0.587f * p[i + 1] + 0.114f * p[i + 2];
        for (int c = 0; c < 3; ++c) p[i + c] = clamp8(lerp(p[i + c], g, t));
    }
}
