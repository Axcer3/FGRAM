#include "core/FilterStack.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

#include "core/BlurFilter.h"
#include "core/BrightnessFilter.h"
#include "core/ContrastFilter.h"
#include "core/GrayscaleFilter.h"
#include "core/TintFilter.h"

void FilterStack::clear() { filters_.clear(); }

bool FilterStack::empty() const { return filters_.empty(); }

std::size_t FilterStack::size() const { return filters_.size(); }

const Filter& FilterStack::operator[](std::size_t i) const { return *filters_.at(i); }

FilterStack& FilterStack::operator=(const FilterStack& other) {
    if (this == &other) return *this;
    std::vector<std::unique_ptr<Filter>> copy;
    for (const auto& f : other.filters_) copy.push_back(f->clone());
    filters_ = std::move(copy);
    return *this;
}

const std::vector<char>& FilterStack::availableCodes() {
    static const std::vector<char> codes = {'g', 'b', 'c', 'u', 't'};
    return codes;
}

std::unique_ptr<Filter> FilterStack::makeFilter(char code, int strength) {
    std::unique_ptr<Filter> f;
    switch (code) {
        case 'g': f = std::make_unique<GrayscaleFilter>(); break;
        case 'b': f = std::make_unique<BrightnessFilter>(); break;
        case 'c': f = std::make_unique<ContrastFilter>(); break;
        case 'u': f = std::make_unique<BlurFilter>(); break;
        case 't': f = std::make_unique<TintFilter>(); break;
        default: return nullptr;
    }
    f->setStrength(strength);
    return f;
}

std::unique_ptr<Filter> FilterStack::makeFilter(char code) {
    auto f = makeFilter(code, 0);
    if (f) f->setStrength(f->defaultStrength());
    return f;
}

FilterStack FilterStack::fromPreset(int preset) {
    FilterStack s;
    switch (preset) {
        case 1: s.add(makeFilter('g', 100)); break;                                      // Mono
        case 2: s.add(makeFilter('t', 60)); break;                                       // Warm
        case 3: s.add(makeFilter('t', -60)); break;                                      // Cool
        case 4: s.add(makeFilter('c', 40)); break;                                       // Vivid
        case 5: s.add(makeFilter('b', 14)); s.add(makeFilter('c', -25)); break;          // Fade
        default: break;
    }
    return s;
}

FilterStack FilterStack::fromSpec(const std::string& spec) {
    FilterStack s;
    std::size_t i = 0;
    while (i < spec.size()) {
        std::size_t comma = spec.find(',', i);
        std::string piece = spec.substr(i, comma == std::string::npos ? std::string::npos : comma - i);
        i = comma == std::string::npos ? spec.size() : comma + 1;
        if (piece.size() < 2) continue;
        char* end = nullptr;
        long v = std::strtol(piece.c_str() + 1, &end, 10);
        if (end == piece.c_str() + 1 || *end != '\0') continue;
        if (auto f = makeFilter(piece[0], static_cast<int>(v))) s.add(std::move(f));
    }
    return s;
}

std::string FilterStack::spec() const {
    std::string out;
    for (const auto& f : filters_) {
        if (!out.empty()) out += ',';
        out += f->code();
        out += std::to_string(f->strength());
    }
    return out;
}

FilterStack& FilterStack::add(std::unique_ptr<Filter> f) {
    if (!f) return *this;
    remove(f->code());
    filters_.push_back(std::move(f));
    return *this;
}

bool FilterStack::remove(char code) {
    auto it = std::find_if(filters_.begin(), filters_.end(), [&](const auto& f) { return f->code() == code; });
    if (it == filters_.end()) return false;
    filters_.erase(it);
    return true;
}

bool FilterStack::has(char code) const { return find(code) != nullptr; }

Filter* FilterStack::find(char code) const {
    for (const auto& f : filters_)
        if (f->code() == code) return f.get();
    return nullptr;
}

void FilterStack::operator()(Picture& pic) const {
    for (const auto& f : filters_) (*f)(pic);
}

FilterStack::FilterStack(const FilterStack& other) {
    for (const auto& f : other.filters_) filters_.push_back(f->clone());
}
