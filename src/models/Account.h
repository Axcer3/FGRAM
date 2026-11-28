#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/QuietHours.h"
#include "core/Time.h"
#include "models/Badge.h"
#include "models/Entity.h"
#include "models/SocialGraph.h"

// Abstract account. Student, Faculty, Society and Bot accounts differ in
// permissions and in the extra data they carry; everything shared lives here.
// All fields are private: callers go through validating setters, so an
// Account can never be left in an invalid state.
class Account : public Entity {
public:
    // A1: the sign-up rules, kept here on the account. "" when valid, otherwise the reason.
    static std::string usernameProblem(const std::string& name);       // 3-20 chars: a-z 0-9 _ .
    static std::string displayNameProblem(const std::string& name);    // 1-30 chars
    static std::string passwordProblem(const std::string& plain);    // at least 6 chars

    Account() = default;   // only for loading a record, which then reads itself
    // Establishes the invariants: throws std::invalid_argument for an invalid name, so no
    // screen and no manager can ever hold an invalid account.
    Account(const std::string& username, const std::string& displayName);

    // --- polymorphic behaviour -------------------------------------------------
    virtual std::string typeName() const = 0;
    virtual std::string subtitle() const { return ""; }      // roll number, department, ...
    virtual std::string rollNumber() const { return ""; }    // only students have one (users_index.txt)
    virtual bool canPostNotices() const { return false; }
    virtual bool canCreateEvents() const { return false; }
    virtual bool isBot() const { return false; }
    virtual bool isAdmin() const { return false; }
    virtual bool hasMembers() const { return false; }                 // societies: Join / Members
    virtual std::string autoReply(const std::string&) { return ""; }  // M6: only the bot answers by itself
    virtual std::string searchSection() const { return "People"; }    // heading in search results
    // Who may change what: asked of the account, so each account type answers for itself.
    virtual bool canEditPost(int postAuthorId) const { return postAuthorId == id(); }
    virtual bool canDeletePost(int postAuthorId) const { return postAuthorId == id(); }
    virtual bool canDeleteComment(int commentAuthorId, int postAuthorId) const {
        return commentAuthorId == id() || postAuthorId == id();
    }
    virtual std::unique_ptr<Account> clone() const = 0;      // deep copy

    // --- the visibility rule (A5, R4) ---------------------------------------------
    // Written once, here on the account, and asked by the feed, explore, search, profile,
    // story row, chats and notifications - no screen carries its own checks.
    bool visibleTo(int viewerId, const SocialGraph& g) const;          // name and avatar: hidden only by a block
    bool contentVisibleTo(int viewerId, const SocialGraph& g) const;   // posts and stories: block + private rule
    bool feedShows(int viewerId, const SocialGraph& g) const;          // also hidden when the viewer muted us
    // A comment by commenterId on one of this account's posts: if we restricted the commenter,
    // only the two of us see it.
    bool commentVisible(int commenterId, int viewerId, const SocialGraph& g) const;

    // --- profile (validated) ---------------------------------------------------
    const std::string& username() const { return username_; }
    const std::string& displayName() const { return displayName_; }
    const std::string& bio() const { return bio_; }
    int avatarSeed() const { return avatarSeed_; }
    bool isPrivate() const { return private_; }
    const Time& createdAt() const { return createdAt_; }

    bool setUsername(const std::string& name);       // 3-20 chars: a-z 0-9 _ .
    bool setDisplayName(const std::string& name);    // 1-30 chars
    bool setBio(const std::string& bio);             // up to 150 chars
    Account& setAvatarSeed(int seed) { avatarSeed_ = seed; return *this; }
    Account& setPrivate(bool p) { private_ = p; return *this; }

    // --- credentials -----------------------------------------------------------
    bool setPassword(const std::string& plain);      // false when shorter than 6 chars
    bool checkPassword(const std::string& plain) const;

    // --- preferences -----------------------------------------------------------
    bool darkTheme() const { return dark_; }
    bool calmMode() const { return calm_; }
    Account& setDarkTheme(bool v) { dark_ = v; return *this; }
    Account& setCalmMode(bool v) { calm_ = v; return *this; }
    // X9: calm mode keeps quiet during these hours and sends one digest afterwards.
    const QuietHours& quietHours() const { return quiet_; }
    Account& setQuietHours(const QuietHours& q) { quiet_ = q; return *this; }
    bool inQuietHours(const Time& now) const { return calm_ && quiet_.contains(now); }

    // --- streaks and badges ----------------------------------------------------
    void recordPost(const Time& when);
    int currentStreak(const Time& now) const;
    BadgeStats badgeStats(int postCount, int followerCount, int likesReceived, const Time& now) const;
    std::vector<std::string> badges(int postCount, int followerCount, const Time& now, int likesReceived = 0) const;

    // --- recent searches (Q3): the list bounds itself to kMaxRecent items ---------
    static constexpr std::size_t kMaxRecent = 8;
    void addRecentSearch(const std::string& query);
    bool removeRecentSearch(const std::string& query);
    void clearRecentSearches() { recent_.clear(); }
    const std::vector<std::string>& recentSearches() const { return recent_; }

    // --- storage ---------------------------------------------------------------
    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    std::string username_;
    std::string displayName_;
    std::string bio_;
    std::string salt_;
    std::string hash_;
    int avatarSeed_ = 0;
    bool private_ = false;
    Time createdAt_;
    bool dark_ = false;
    bool calm_ = false;
    QuietHours quiet_{22, 7};
    int streak_ = 0;
    long long lastPostDay_ = -10;
    std::vector<std::string> recent_;
};
