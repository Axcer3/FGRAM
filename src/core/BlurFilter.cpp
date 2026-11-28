#include "core/BlurFilter.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

BlurFilter::BlurFilter(int strength) : Filter(strength) {}

std::string BlurFilter::name() const { return "Blur"; }

char BlurFilter::code() const { return 'u'; }

std::unique_ptr<Filter> BlurFilter::clone() const { return std::make_unique<BlurFilter>(*this); }

int BlurFilter::defaultStrength() const { return 40; }

void BlurFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    int radius = static_cast<int>(amount() * 6.f + 0.5f);  // 0..6 pixel box radius
    if (radius <= 0) return;
    const int w = pic.width(), h = pic.height();
    std::vector<float> tmp(pic.byteSize());
    const std::uint8_t* src = pic.data();
    // horizontal pass
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            for (int c = 0; c < 4; ++c) {
                float sum = 0;
                for (int k = -radius; k <= radius; ++k) sum += src[(static_cast<std::size_t>(y) * w + std::clamp(x + k, 0, w - 1)) * 4 + c];
                tmp[(static_cast<std::size_t>(y) * w + x) * 4 + c] = sum / static_cast<float>(2 * radius + 1);
            }
    // vertical pass
    std::uint8_t* dst = pic.data();
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            for (int c = 0; c < 4; ++c) {
                float sum = 0;
                for (int k = -radius; k <= radius; ++k) sum += tmp[(static_cast<std::size_t>(std::clamp(y + k, 0, h - 1)) * w + x) * 4 + c];
                dst[(static_cast<std::size_t>(y) * w + x) * 4 + c] = clamp8(sum / static_cast<float>(2 * radius + 1));
            }
}
