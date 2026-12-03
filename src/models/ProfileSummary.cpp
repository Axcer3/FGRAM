#include "models/ProfileSummary.h"

#include <ostream>

#include "core/TextUtil.h"

ProfileSummary::ProfileSummary(std::string username, std::string displayName, std::string type, std::string subtitle)
    : username_(std::move(username)), displayName_(std::move(displayName)), type_(std::move(type)),
      subtitle_(std::move(subtitle)) {}

ProfileSummary &ProfileSummary::setCounts(int posts, int followers, int following, int likes, int streak)
{
    posts_ = posts;
    followerCount_ = followers;
    followingCount_ = following;
    likes_ = likes;
    streak_ = streak;
    return *this;
}

ProfileSummary &ProfileSummary::addPost(const PostLine &line)
{
    postLines_.push_back(line);
    for (const auto &t : TextUtil::hashtags(line.preview))
        ++tags_[t];
    return *this;
}

std::ostream &operator<<(std::ostream &os, const ProfileSummary &s)
{
    os << "FASTagram summary for @" << s.username_ << "\n";
    os << "Generated: " << Time::now() << "\n\n";
    os << "Name:      " << s.displayName_ << "\n";
    os << "Type:      " << s.type_ << (s.subtitle_.empty() ? "" : " (" + s.subtitle_ + ")") << "\n";
    os << "Joined:    " << s.joined_ << "\n";
    os << "Private:   " << (s.private_ ? "yes" : "no") << "\n";
    os << "Bio:       " << s.bio_ << "\n\n";
    os << "Posts:     " << s.posts_ << "\n";
    os << "Followers: " << s.followerCount_ << "\n";
    os << "Following: " << s.followingCount_ << "\n";
    os << "Likes received: " << s.likes_ << "\n";
    os << "Streak:    " << s.streak_ << " day(s)\n";
    os << "Badges:    ";
    for (const auto &b : s.badges_)
        os << b << "; ";
    os << "\n\nYour posts:\n";
    for (const auto &p : s.postLines_)
        os << "  #" << p.id << " [" << p.kind << "] " << p.created << " - " << p.likes << " likes, " << p.comments
           << " comments - " << p.preview << "\n";
    os << "\nHashtags you use:\n";
    for (const auto &kv : s.tags_)
        os << "  #" << kv.first << " x" << kv.second << "\n";
    os << "\nFollowers:\n";
    for (const auto &h : s.followers_)
        os << "  " << h << "\n";
    os << "\nFollowing:\n";
    for (const auto &h : s.following_)
        os << "  " << h << "\n";
    return os;
}
