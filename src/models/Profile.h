#pragma once
#include <vector>

#include "models/Account.h"
#include "models/Post.h"

// R1: a profile is an account together with its posts - built from them (composition of
// references), never a copy - plus its follow counts. Every count is a const member function
// that only reads.
class Profile {
public:
    Profile(const Account& account, std::vector<const Post*> posts, int followers, int following);

    const Account& account() const { return account_; }
    const std::vector<const Post*>& posts() const { return posts_; }
    int postCount() const { return static_cast<int>(posts_.size()); }
    int followerCount() const { return followers_; }
    int followingCount() const { return following_; }
    int likesReceived() const;           // sum over the posts
    int pinnedCount() const;

private:
    const Account& account_;
    std::vector<const Post*> posts_;
    int followers_;
    int following_;
};
