#pragma once
#include <memory>
#include <string>
#include <vector>
#include "core/QuietHours.h"
#include "core/Time.h"
#include "models/Badge.h"
#include "models/Entity.h"
#include "models/SocialGraph.h"
using namespace std;

class Account : public Entity {
public:
    static string usernameProblem(const string& name);
    static string displayNameProblem(const string& name);
    static string passwordProblem(const string& plain);

    Account() = default;
    Account(const string& username, const string& displayName);

    virtual string typeName() const = 0;
    virtual string subtitle() const { return ""; }
    virtual string rollNumber() const { return ""; }
    virtual bool canPostNotices() const { return false; }
    virtual bool canCreateEvents() const { return false; }
    virtual bool isBot() const { return false; }
    virtual bool isAdmin() const { return false; }
    virtual bool hasMembers() const { return false; }
    virtual string autoReply(const string&) { return ""; }
    virtual string searchSection() const { return "People"; }
    virtual bool canEditPost(int postAuthorId) const { return postAuthorId == id(); }
    virtual bool canDeletePost(int postAuthorId) const { return postAuthorId == id(); }
    virtual bool canDeleteComment(int commentAuthorId, int postAuthorId) const {
        return commentAuthorId == id() || postAuthorId == id();
    }
    virtual unique_ptr<Account> clone() const = 0;

    bool visibleTo(int viewerId, const SocialGraph& g) const;
    bool contentVisibleTo(int viewerId, const SocialGraph& g) const;
    bool feedShows(int viewerId, const SocialGraph& g) const;
    bool commentVisible(int commenterId, int viewerId, const SocialGraph& g) const;

    const string& username() const { return username_; }
    const string& displayName() const { return displayName_; }
    const string& bio() const { return bio_; }
    int avatarSeed() const { return avatarSeed_; }
    bool isPrivate() const { return private_; }
    const Time& createdAt() const { return createdAt_; }

    bool setUsername(const string& name);
    bool setDisplayName(const string& name);
    bool setBio(const string& bio);
    Account& setAvatarSeed(int seed) { avatarSeed_ = seed; return *this; }
    Account& setPrivate(bool p) { private_ = p; return *this; }

    bool setPassword(const string& plain);
    bool checkPassword(const string& plain) const;

    bool darkTheme() const { return dark_; }
    bool calmMode() const { return calm_; }
    Account& setDarkTheme(bool v) { dark_ = v; return *this; }
    Account& setCalmMode(bool v) { calm_ = v; return *this; }
    const QuietHours& quietHours() const { return quiet_; }
    Account& setQuietHours(const QuietHours& q) { quiet_ = q; return *this; }
    bool inQuietHours(const Time& now) const { return calm_ && quiet_.contains(now); }

    void recordPost(const Time& when);
    int currentStreak(const Time& now) const;
    BadgeStats badgeStats(int postCount, int followerCount, int likesReceived, const Time& now) const;
    vector<string> badges(int postCount, int followerCount, const Time& now, int likesReceived = 0) const;

    static constexpr size_t kMaxRecent = 8;
    void addRecentSearch(const string& query);
    bool removeRecentSearch(const string& query);
    void clearRecentSearches() { recent_.clear(); }
    const vector<string>& recentSearches() const { return recent_; }

    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    string username_;
    string displayName_;
    string bio_;
    string salt_;
    string hash_;
    int avatarSeed_ = 0;
    bool private_ = false;
    Time createdAt_;
    bool dark_ = false;
    bool calm_ = false;
    QuietHours quiet_{22, 7};
    int streak_ = 0;
    long long lastPostDay_ = -10;
    vector<string> recent_;
};   