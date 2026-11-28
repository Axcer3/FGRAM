#pragma once
#include <string>
#include <utility>
#include <vector>

#include "core/TagEntry.h"
#include "core/UserIndexEntry.h"
#include "models/Account.h"
#include "models/Post.h"
#include "services/FileManager.h"
#include "services/Repository.h"

// The two text indexes of section 5, rebuilt from the binary files whenever they change:
//   users_index.txt - "username, roll number, Id": login finds an Id without reading every account;
//   tags.txt        - "#tag id id id": the tag page and tag search read the post Ids from here.
// If a line is damaged the file raises TextFileError and the startup check rebuilds it.
class TextIndex {
public:
    static constexpr const char* kUsers = "users_index.txt";
    static constexpr const char* kTags = "tags.txt";

    explicit TextIndex(const FileManager& files) : files_(files) {}

    void rebuildUsers(const Repository<Account>& accounts) const;
    void rebuildTags(const Repository<Post>& posts, const Time& now) const;
    void check() const;                              // reads both files; throws TextFileError if damaged

    int idOf(const std::string& username) const;     // 0 when the name is not in the index
    std::vector<int> postsWithTag(const std::string& tag) const;   // tag without '#', any case
    std::vector<std::pair<std::string, int>> topTags(std::size_t n) const;   // busiest first
    std::vector<std::string> tagsStartingWith(const std::string& prefix, std::size_t n) const;

private:
    std::vector<TagEntry> tags() const;              // never throws: a damaged file is rebuilt at start-up
    const FileManager& files_;
};
