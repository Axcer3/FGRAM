#include "services/SearchEngine.h"

#include <algorithm>

#include "core/SearchHit.h"
#include "core/SearchQuery.h"
#include "core/TextUtil.h"
#include "services/Services.h"

std::vector<Account*> SearchEngine::people(const std::string& query, int viewerId, std::size_t limit) const {
    SearchQuery q(query);
    std::vector<Account*> out;
    if (q.empty() || q.isTag()) return out;
    std::vector<SearchHit> hits;
    for (const auto& a : s_.accounts().items()) {
        if (a->isBot() && !q.score(a->username())) continue;
        if (!a->visibleTo(viewerId, s_.follows())) continue;   // blocked people never appear
        int score = std::max({q.score(a->username()), q.score(a->displayName()), q.score(a->subtitle())});
        if (q.roll().valid() && RollNumber(a->rollNumber()) == q.roll()) score = 4;   // exact roll number
        if (score > 0) hits.emplace_back(a->id(), score, a->username());
    }
    std::sort(hits.begin(), hits.end());   // SearchHit::operator<
    for (const auto& h : hits) {
        if (out.size() >= limit) break;
        out.push_back(s_.users().byId(h.id()));
    }
    return out;
}

std::vector<Post*> SearchEngine::postsWithTag(const std::string& tag, int viewerId) const {
    std::vector<Post*> out;
    for (int id : s_.index().postsWithTag(tag)) {
        Post* p = s_.postRepo().find(id);
        if (p && s_.feed().canView(*p, viewerId)) out.push_back(p);
    }
    FeedService::sortPosts(out, NewestFirstOrder());
    return out;
}

std::vector<Post*> SearchEngine::posts(const std::string& query, int viewerId) const {
    SearchQuery q(query);
    if (q.empty()) return {};
    if (q.isTag()) return postsWithTag(q.text(), viewerId);
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (!s_.feed().canView(*p, viewerId) || !p->isPublished(Time::now())) continue;
        if (q.score(p->caption()) > 0 || q.score(p->detailLine()) > 0) out.push_back(p.get());
    }
    FeedService::sortPosts(out, NewestFirstOrder());
    return out;
}

std::vector<std::string> SearchEngine::tags(const std::string& prefix, std::size_t limit) const {
    SearchQuery q(prefix);
    return s_.index().tagsStartingWith(q.text(), limit);
}

std::vector<int> SearchEngine::filterPeople(const std::vector<int>& ids, const std::string& query) const {
    SearchQuery q(query);
    if (q.empty()) return ids;
    std::vector<int> out;
    for (int id : ids)
        if (Account* a = s_.users().byId(id))
            if (q.score(a->username()) > 0 || q.score(a->displayName()) > 0) out.push_back(id);
    return out;
}

std::vector<Account*> SearchEngine::suggestions(int viewerId, std::size_t n) const {
    FollowManager& f = s_.follows();
    std::vector<int> mine = f.following(viewerId);
    std::vector<SearchHit> hits;
    for (const auto& a : s_.accounts().items()) {
        int id = a->id();
        if (id == viewerId || a->isBot() || a->isAdmin() || !a->visibleTo(viewerId, f)) continue;
        if (f.isFollowing(viewerId, id) || f.hasRequested(viewerId, id)) continue;
        int mutual = 0;
        for (int m : mine)
            if (f.isFollowing(m, id)) ++mutual;
        hits.emplace_back(id, mutual * 100 + f.followerCount(id), a->username());
    }
    std::sort(hits.begin(), hits.end());
    std::vector<Account*> out;
    for (std::size_t i = 0; i < hits.size() && i < n; ++i) out.push_back(s_.users().byId(hits[i].id()));
    return out;
}

void SearchEngine::remember(int userId, const std::string& query) {
    Account* a = s_.users().byId(userId);
    if (!a || TextUtil::trim(query).empty()) return;
    a->addRecentSearch(query);
    s_.users().save();
}

void SearchEngine::forget(int userId, const std::string& query) {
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
