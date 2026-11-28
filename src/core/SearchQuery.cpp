#include "core/SearchQuery.h"

#include "core/TextUtil.h"

SearchQuery::SearchQuery(const std::string& raw) {
    std::string t = TextUtil::trim(raw);
    if (!t.empty() && t[0] == '#') {
        tag_ = true;
        t.erase(0, 1);
    } else if (!t.empty() && t[0] == '@') {
        mention_ = true;
        t.erase(0, 1);
    }
    text_ = TextUtil::lower(t);
    roll_ = RollNumber(text_);
}

int SearchQuery::score(const std::string& candidate) const {
    if (text_.empty()) return 0;
    std::string c = TextUtil::lower(candidate);
    if (c == text_) return 3;
    if (TextUtil::startsWith(c, text_)) return 2;
    return c.find(text_) != std::string::npos ? 1 : 0;
}
