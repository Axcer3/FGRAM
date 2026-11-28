#include "models/Account.h"
#include "models/BadgeCatalog.h"
#include <stdexcept>
#include "core/PasswordHasher.h"
#include "core/TextUtil.h"
using namespace std;

string Account::usernameProblem(const string& name) {
    return TextUtil::isValidUsername(name) ? "" : "Username: 3-20 characters, a-z, 0-9, _ or . only.";
}

string Account::displayNameProblem(const string& name) {
    string t = TextUtil::trim(name);
    return (t.empty() || t.size() > 30) ? "Enter a name (1-30 characters)." : "";
}

string Account::passwordProblem(const string& plain) {
    return plain.size() < 6 ? "Password must be at least 6 characters." : "";
}

Account::Account(const string& username, const string& displayName) : createdAt_(Time::now()) {
    if (!setUsername(username)) throw invalid_argument(usernameProblem(username));
    if (!setDisplayName(displayName)) throw invalid_argument(displayNameProblem(displayName));
    avatarSeed_ = (int)(username.size() * 7 + (username.empty() ? 0 : username[0]));
}

bool Account::setUsername(const string& name) {
    if (!usernameProblem(name).empty()) return false;
    username_ = name;
    return true;
}

bool Account::setDisplayName(const string& name) {
    if (!displayNameProblem(name).empty()) return false;
    displayName_ = TextUtil::trim(name);
    return true;
}

bool Account::setBio(const string& bio) {
    if (bio.size() > 150) return false;
    bio_ = bio;
    return true;
}

bool Account::setPassword(const string& plain) {
    if (!passwordProblem(plain).empty()) return false;
    salt_ = PasswordHasher::makeSalt();
    hash_ = PasswordHasher::hash(plain, salt_);
    return true;
}

bool Account::checkPassword(const string& plain) const {
    if (salt_.empty()) return false;
    return PasswordHasher::verify(plain, salt_, hash_);
}

void Account::recordPost(const Time& when) {
    long long day = when.dayNumber();
    if (day == lastPostDay_) return;
    streak_ = (day == lastPostDay_ + 1) ? streak_ + 1 : 1;
    lastPostDay_ = day;
}

int Account::currentStreak(const Time& now) const {
    return (now.dayNumber() - lastPostDay_ <= 1) ? streak_ : 0;
}

BadgeStats Account::badgeStats(int postCount, int followerCount, int likesReceived, const Time& now) const {
    BadgeStats s;
    s.posts = postCount;
    s.followers = followerCount;
    s.streakDays = currentStreak(now);
    s.likesReceived = likesReceived;
    return s;
}

vector<string> Account::badges(int postCount, int followerCount, const Time& now, int likesReceived) const {
    return BadgeCatalog::earnedNames(badgeStats(postCount, followerCount, likesReceived, now));
}

void Account::addRecentSearch(const string& query) {
    string q = TextUtil::trim(query);
    if (q.empty()) return;

    // Remove if already present
    for (int i = 0; i < (int)recent_.size(); i++) {
        if (recent_[i] == q) {
            recent_.erase(recent_.begin() + i);
            break;
        }
    }

    // Insert at front
    recent_.insert(recent_.begin(), q);

    // Keep at most kMaxRecent
    if (recent_.size() > kMaxRecent) recent_.pop_back();
}

void Account::write(BinaryWriter& out) const {
    out.writeString(username_).writeString(displayName_).writeString(bio_);
    out.writeString(salt_).writeString(hash_);
    out.writeInt(avatarSeed_).writeBool(private_).writeTime(createdAt_);
    out.writeBool(dark_).writeBool(calm_).writeInt(quiet_.start()).writeInt(quiet_.end());
    out.writeInt(streak_).writeInt64(lastPostDay_);
    out.writeStrings(recent_);
    writeExtra(out);
}

void Account::read(BinaryReader& in) {
    username_ = in.readString();
    displayName_ = in.readString();
    bio_ = in.readString();
    salt_ = in.readString();
    hash_ = in.readString();
    avatarSeed_ = in.readInt();
    private_ = in.readBool();
    createdAt_ = in.readTime();
    dark_ = in.readBool();
    calm_ = in.readBool();
    int qs = in.readInt();
    quiet_ = QuietHours(qs, in.readInt());
    streak_ = in.readInt();
    lastPostDay_ = in.readInt64();
    recent_ = in.readStrings();
    readExtra(in);
}

bool Account::visibleTo(int viewerId, const SocialGraph& g) const {
    return viewerId == id() || !g.blockedEither(viewerId, id());
}

bool Account::contentVisibleTo(int viewerId, const SocialGraph& g) const {
    if (viewerId == id()) return true;
    if (!visibleTo(viewerId, g)) return false;
    return !private_ || g.isFollowing(viewerId, id());
}

bool Account::feedShows(int viewerId, const SocialGraph& g) const {
    return contentVisibleTo(viewerId, g) && (viewerId == id() || !g.isMuted(viewerId, id()));
}

bool Account::commentVisible(int commenterId, int viewerId, const SocialGraph& g) const {
    if (!g.isRestricted(id(), commenterId)) return true;
    return viewerId == id() || viewerId == commenterId;
}

bool Account::removeRecentSearch(const string& query) {
    for (int i = 0; i < (int)recent_.size(); i++) {
        if (recent_[i] == query) {
            recent_.erase(recent_.begin() + i);
            return true;
        }
    }
    return false;
}   