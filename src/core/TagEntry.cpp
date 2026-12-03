#include <exception>
#include "core/TagEntry.h"

#include <istream>
#include <ostream>
#include <sstream>

TagEntry::TagEntry(std::string tag, std::vector<int> postIds) : tag_(std::move(tag)), ids_(std::move(postIds)) {}

std::ostream& operator<<(std::ostream& os, const TagEntry& e) {
    os << '#' << e.tag_;
    for (int id : e.ids_) os << ' ' << id;
    return os;
}

std::istream& operator>>(std::istream& is, TagEntry& e) {
    std::string line;
    if (!std::getline(is, line)) return is;
    std::istringstream ss(line);
    std::string tag;
    e = TagEntry();
    if (!(ss >> tag) || tag.size() < 2 || tag[0] != '#') {
        is.setstate(std::ios::failbit);
        return is;
    }
    e.tag_ = tag.substr(1);
    std::string word;
    while (ss >> word) {
        for (char c : word)
            if (c < '0' || c > '9') {
                is.setstate(std::ios::failbit);
                return is;
            }
try {
    e.ids_.push_back(std::stoi(word));
} catch (const std::exception&) {
    is.setstate(std::ios::failbit);
    return is;
}    }
    if (e.ids_.empty()) is.setstate(std::ios::failbit);
    return is;
}
