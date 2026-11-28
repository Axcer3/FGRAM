#pragma once
#include <iosfwd>
#include <string>
#include <vector>

// One line of tags.txt: a hashtag followed by the Ids of its posts, e.g. "#fastnuces 3 7 12".
class TagEntry {
public:
    TagEntry() = default;
    TagEntry(std::string tag, std::vector<int> postIds);

    const std::string& tag() const { return tag_; }           // without the '#'
    const std::vector<int>& postIds() const { return ids_; }
    std::size_t count() const { return ids_.size(); }

    friend std::ostream& operator<<(std::ostream& os, const TagEntry& e);
    friend std::istream& operator>>(std::istream& is, TagEntry& e);   // fails when the line is damaged

private:
    std::string tag_;
    std::vector<int> ids_;
};
