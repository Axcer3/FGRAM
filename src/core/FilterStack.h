#pragma once
#include <memory>
#include <string>
#include <vector>
#include "core/Picture.h"
#include "core/Filter.h"

// An ordered stack of filters applied one after another. Copying a stack deep-copies its filters.
class FilterStack {
public:
    FilterStack() = default;
    FilterStack(const FilterStack& other);
    FilterStack& operator=(const FilterStack& other);
    FilterStack(FilterStack&&) noexcept = default;
    FilterStack& operator=(FilterStack&&) noexcept = default;

    // Kinds the UI can offer, in display order. makeFilter(code, strength) builds one (nullptr for unknown codes).
    static const std::vector<char>& availableCodes();
    static std::unique_ptr<Filter> makeFilter(char code, int strength);
    static std::unique_ptr<Filter> makeFilter(char code);   // with its default strength

    // Old "preset number" posts (0 Original, 1 Mono, 2 Warm, 3 Cool, 4 Vivid, 5 Fade) become a stack.
    static FilterStack fromPreset(int preset);
    // "g100,b30" <-> stack. Unknown or malformed pieces are skipped.
    static FilterStack fromSpec(const std::string& spec);
    std::string spec() const;

    FilterStack& add(std::unique_ptr<Filter> f);        // appended on top; replaces a filter of the same kind
    bool remove(char code);
    bool has(char code) const;
    Filter* find(char code) const;
    void clear();
    bool empty() const;
    std::size_t size() const;
    const Filter& operator[](std::size_t i) const;

    void operator()(Picture& pic) const;                // runs every filter in order

private:
    std::vector<std::unique_ptr<Filter>> filters_;
};
    