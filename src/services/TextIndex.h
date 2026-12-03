#pragma once

#include <string>
#include <vector>
#include <utility>
#include <cstddef>

#include "core/TagEntry.h"
#include "core/UserIndexEntry.h"
#include "models/Account.h"
#include "models/Post.h"
#include "services/FileManager.h"
#include "services/Repository.h"

class TextIndex {
public:

    static constexpr const char* kUsers = "users_index.txt";
    static constexpr const char* kTags = "tags.txt";

    TextIndex(const FileManager& files)
        : files_(files) {
    }

    void rebuildUsers(const Repository<Account>& accounts) const;

    void rebuildTags(const Repository<Post>& posts, const Time& now) const;

    void check() const;

    int idOf(const std::string& username) const;

    std::vector<int> postsWithTag(const std::string& tag) const;

    std::vector<std::pair<std::string, int>> topTags(std::size_t n) const;

    std::vector<std::string> tagsStartingWith(
        const std::string& prefix,
        std::size_t n
    ) const;

private:

    std::vector<TagEntry> tags() const;

    const FileManager& files_;
};
