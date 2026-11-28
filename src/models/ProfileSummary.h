#pragma once
#include <iosfwd>
#include <map>
#include <string>
#include <vector>

#include "core/Time.h"

// A readable summary of one account (D5): built by ExportService from the account, its posts
// and its follow lists, and printed like any value through the non-member operator<<.
// The same << writes export_<username>.txt and can print to the console.
class ProfileSummary {
public:
    struct PostLine {
        int id = 0;
        std::string kind;
        Time created;
        int likes = 0;
        int comments = 0;
        std::string preview;
    };

    ProfileSummary(std::string username, std::string displayName, std::string type, std::string subtitle);

    ProfileSummary& setJoined(const Time& t) { joined_ = t; return *this; }
    ProfileSummary& setPrivate(bool p) { private_ = p; return *this; }
    ProfileSummary& setBio(const std::string& b) { bio_ = b; return *this; }
    ProfileSummary& setCounts(int posts, int followers, int following, int likes, int streak);
    ProfileSummary& addBadge(const std::string& b) { badges_.push_back(b); return *this; }
    ProfileSummary& addPost(const PostLine& line);
    ProfileSummary& addFollower(const std::string& handle) { followers_.push_back(handle); return *this; }
    ProfileSummary& addFollowing(const std::string& handle) { following_.push_back(handle); return *this; }

    const std::string& username() const { return username_; }
    int postCount() const { return posts_; }

    friend std::ostream& operator<<(std::ostream& os, const ProfileSummary& s);

private:
    std::string username_, displayName_, type_, subtitle_, bio_;
    Time joined_;
    bool private_ = false;
    int posts_ = 0, followerCount_ = 0, followingCount_ = 0, likes_ = 0, streak_ = 0;
    std::vector<std::string> badges_;
    std::vector<PostLine> postLines_;
    std::map<std::string, int> tags_;
    std::vector<std::string> followers_, following_;
};
