#include "services/TextIndex.h"

#include <algorithm>
#include <map>

#include "core/TextUtil.h"

void TextIndex::rebuildUsers(const Repository<Account>& accounts) const {
    std::vector<UserIndexEntry> lines;
    for (const auto& a : accounts.items()) lines.emplace_back(a->username(), a->rollNumber(), a->id());
    files_.writeAll(kUsers, lines);
}

void TextIndex::rebuildTags(const Repository<Post>& posts, const Time& now) const {
    std::map<std::string, std::vector<int>> ids;
    for (const auto& p : posts.items()) {
        if (!p->isPublished(now) || p->archived()) continue;
        for (const auto& tag : p->hashtags()) ids[tag].push_back(p->id());
    }
    std::vector<TagEntry> lines;
    for (auto& kv : ids) lines.emplace_back(kv.first, kv.second);
    std::stable_sort(lines.begin(), lines.end(),
                     [](const TagEntry& a, const TagEntry& b) { return a.count() > b.count(); });
    files_.writeAll(kTags, lines);
}

void TextIndex::check() const {
    files_.readAll<UserIndexEntry>(kUsers);
    files_.readAll<TagEntry>(kTags);
}

int TextIndex::idOf(const std::string& username) const {
    std::string u = TextUtil::lower(TextUtil::trim(username));
    try {
        for (const auto& e : files_.readAll<UserIndexEntry>(kUsers))
            if (e.username() == u) return e.id();
    } catch (const TextFileError&) {
    }
    return 0;
}

std::vector<TagEntry> TextIndex::tags() const {
    try {
        return files_.readAll<TagEntry>(kTags);
    } catch (const TextFileError&) {
        return {};
    }
}

std::vector<int> TextIndex::postsWithTag(const std::string& tag) const {
    std::string t = TextUtil::lower(tag);
    if (!t.empty() && t[0] == '#') t = t.substr(1);
    for (const auto& e : tags())
        if (e.tag() == t) return e.postIds();
    return {};
}

std::vector<std::pair<std::string, int>> TextIndex::topTags(std::size_t n) const {
    std::vector<std::pair<std::string, int>> out;
    for (const auto& e : tags()) {
        if (out.size() >= n) break;
        out.emplace_back(e.tag(), static_cast<int>(e.count()));
    }
    return out;
}

std::vector<std::string> TextIndex::tagsStartingWith(const std::string& prefix, std::size_t n) const {
    std::vector<std::string> out;
    std::string p = TextUtil::lower(prefix);
    for (const auto& e : tags()) {
        if (TextUtil::startsWith(e.tag(), p)) out.push_back(e.tag());
        if (out.size() >= n) break;
    }
    return out;
}
