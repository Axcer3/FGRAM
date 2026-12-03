#pragma once

#include <string>
#include <vector>

#include "models/Account.h"
#include "models/Post.h"

using namespace std;

class Services;

class SearchEngine {
public:
    explicit SearchEngine(Services& s) : s_(s) {}

    vector<Account*> people(const string& query, int viewerId, size_t limit = 30) const;
    vector<Post*> posts(const string& query, int viewerId) const;
    vector<Post*> postsWithTag(const string& tag, int viewerId) const;
    vector<string> tags(const string& prefix, size_t limit) const;
    vector<int> filterPeople(const vector<int>& ids, const string& query) const;
    vector<Account*> suggestions(int viewerId, size_t n) const;

    void remember(int userId, const string& query);
    void forget(int userId, const string& query);
    void forgetAll(int userId);

private:
    Services& s_;
};   