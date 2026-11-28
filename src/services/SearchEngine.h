#pragma once
#include <string>
#include <vector>

#include "models/Account.h"
#include "models/Post.h"

class Services;

// Finding people, posts and tags (Q1, Q2, Q3, Q4). All the search rules live in this one
// class: screens only ask and show. Every result passes the account's visibility rule.
class SearchEngine {
public:
    explicit SearchEngine(Services& s) : s_(s) {}

    // Q1: people whose username, name or roll number match, best match first.
    std::vector<Account*> people(const std::string& query, int viewerId, std::size_t limit = 30) const;
    // Q2: posts whose caption or details match; "#tag" gives the posts of that tag.
    std::vector<Post*> posts(const std::string& query, int viewerId) const;
    // Q2: the tag page, answered from the tag index (tags.txt) and the same hashtag parser.
    std::vector<Post*> postsWithTag(const std::string& tag, int viewerId) const;
    std::vector<std::string> tags(const std::string& prefix, std::size_t limit) const;
    // R3: the people of a list (followers, following) whose name matches; an empty query keeps all.
    std::vector<int> filterPeople(const std::vector<int>& ids, const std::string& query) const;
    // Q4: people followed by the people you follow (then popular accounts), never ones you follow.
    std::vector<Account*> suggestions(int viewerId, std::size_t n) const;

    // Q3: the recent searches of one account (the account bounds the list itself).
    void remember(int userId, const std::string& query);
    void forget(int userId, const std::string& query);   // one item
    void forgetAll(int userId);

private:
    Services& s_;
};
