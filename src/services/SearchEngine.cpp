#include "services/SearchEngine.h"

#include "core/SearchHit.h"
#include "core/SearchQuery.h"
#include "core/TextUtil.h"
#include "services/Services.h"

using namespace std;

vector<Account*> SearchEngine::people(const string& query, int viewerId, size_t limit) const {
    SearchQuery q(query);
    vector<Account*> out;
    if (q.empty() || q.isTag()) {
        return out;
    }

    vector<SearchHit> hits;
    for (const auto& a : s_.accounts().items()) {
        if (a->isBot() && !q.score(a->username())) {
            continue;
        }
        if (!a->visibleTo(viewerId, s_.follows())) {
            continue;
        }
        int s1 = q.score(a->username());
        int s2 = q.score(a->displayName());
        int s3 = q.score(a->subtitle());
        int score = s1;
        if (s2 > score) score = s2;
        if (s3 > score) score = s3;
        if (q.roll().valid() && RollNumber(a->rollNumber()) == q.roll()) {
            score = 4;
        }
        if (score > 0) {
            hits.emplace_back(a->id(), score, a->username());
        }
    }

    for (size_t i = 0; i < hits.size(); ++i) {
        for (size_t j = i + 1; j < hits.size(); ++j) {
            if (hits[j] < hits[i]) {
                swap(hits[i], hits[j]);
            }
        }
    }

    for (const auto& h : hits) {
        if (out.size() >= limit) {
            break;
        }
        out.push_back(s_.users().byId(h.id()));
    }
    return out;
}

vector<Post*> SearchEngine::postsWithTag(const string& tag, int viewerId) const {
    vector<Post*> out;
    for (int id : s_.index().postsWithTag(tag)) {
        Post* p = s_.postRepo().find(id);
        if (p && s_.feed().canView(*p, viewerId)) {
            out.push_back(p);
        }
    }
    FeedService::sortPosts(out, NewestFirstOrder());
    return out;
}

vector<Post*> SearchEngine::posts(const string& query, int viewerId) const {
    SearchQuery q(query);
    if (q.empty()) {
        return {};
    }
    if (q.isTag()) {
        return postsWithTag(q.text(), viewerId);
    }
    vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (!s_.feed().canView(*p, viewerId) || !p->isPublished(Time::now())) {
            continue;
        }
        if (q.score(p->caption()) > 0 || q.score(p->detailLine()) > 0) {
            out.push_back(p.get());
        }
    }
    FeedService::sortPosts(out, NewestFirstOrder());
    return out;
}

vector<string> SearchEngine::tags(const string& prefix, size_t limit) const {
    SearchQuery q(prefix);
    return s_.index().tagsStartingWith(q.text(), limit);
}

vector<int> SearchEngine::filterPeople(const vector<int>& ids, const string& query) const {
    SearchQuery q(query);
    if (q.empty()) {
        return ids;
    }
    vector<int> out;
    for (int id : ids) {
        if (Account* a = s_.users().byId(id)) {
            if (q.score(a->username()) > 0 || q.score(a->displayName()) > 0) {
                out.push_back(id);
            }
        }
    }
    return out;
}

vector<Account*> SearchEngine::suggestions(int viewerId, size_t n) const {
    FollowManager& f = s_.follows();
    vector<int> mine = f.following(viewerId);
    vector<SearchHit> hits;
    for (const auto& a : s_.accounts().items()) {
        int id = a->id();
        if (id == viewerId || a->isBot() || a->isAdmin() || !a->visibleTo(viewerId, f)) {
            continue;
        }
        if (f.isFollowing(viewerId, id) || f.hasRequested(viewerId, id)) {
            continue;
        }
        int mutual = 0;
        for (int m : mine) {
            if (f.isFollowing(m, id)) {
                ++mutual;
            }
        }
        hits.emplace_back(id, mutual * 100 + f.followerCount(id), a->username());
    }

    for (size_t i = 0; i < hits.size(); ++i) {
        for (size_t j = i + 1; j < hits.size(); ++j) {
            if (hits[j] < hits[i]) {
                swap(hits[i], hits[j]);
            }
        }
    }

    vector<Account*> out;
    for (size_t i = 0; i < hits.size() && i < n; ++i) {
        out.push_back(s_.users().byId(hits[i].id()));
    }
    return out;
}

void SearchEngine::remember(int userId, const string& query) {
    Account* a = s_.users().byId(userId);
    if (!a || TextUtil::trim(query).empty()) {
        return;
    }
    a->addRecentSearch(query);
    s_.users().save();
}

void SearchEngine::forget(int userId, const string& query) {
    if (Account* a = s_.users().byId(userId)) {
        a->removeRecentSearch(query);
        s_.users().save();
    }
}

void SearchEngine::forgetAll(int userId) {
    if (Account* a = s_.users().byId(userId)) {
        a->clearRecentSearches();
        s_.users().save();
    }
}   