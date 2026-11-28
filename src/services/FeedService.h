#pragma once
#include <vector>

#include "models/Post.h"
#include "models/Profile.h"
#include "services/BoardOrder.h"
#include "services/FeedOrder.h"
#include "services/FollowingOnlyOrder.h"
#include "services/MostLikedOrder.h"
#include "services/NewestFirstOrder.h"

class Services;
class Account;

// Builds every list of posts the screens show (F1, F2, R1, X2 ...). Each list asks the
// author's account the one visibility rule, and is ordered by a FeedOrder functor.
class FeedService {
public:
    explicit FeedService(Services& s) : s_(s) {}

    bool canViewProfile(const Account& owner, int viewerId) const;   // the account's own rule
    bool canView(const Post& post, int viewerId) const;              // may the viewer open this post?

    // F1: posts of followed accounts (and your own), all kinds mixed, in the given order.
    // The pinned notice is shown above the feed, so it is not repeated inside it.
    std::vector<Post*> home(int viewerId, const FeedOrder& order) const;
    Post* pinnedNotice(int viewerId) const;                          // X2: newest notice, above every feed
    std::vector<Post*> explore(int viewerId) const;                  // F2: public posts of others
    std::vector<Post*> profile(int ownerId, int viewerId) const;     // pinned first
    Profile profileOf(const Account& owner, int viewerId) const;     // R1: the account with its posts and counts
    std::vector<Post*> noticesAndEvents(int ownerId, int viewerId) const;   // a society's or teacher's announcements
    std::vector<Post*> archived(int ownerId) const;
    std::vector<Post*> drafts(int ownerId) const;                    // drafts and scheduled posts
    std::vector<Post*> saved(int userId) const;
    std::vector<Post*> board(PostKind kind, int viewerId) const;     // notices, events, lost & found
    Post* nextEvent(int authorId, int viewerId) const;               // the soonest upcoming event, or nullptr

    static void sortPosts(std::vector<Post*>& posts, const FeedOrder& order);

private:
    bool listable(const Post& post, int viewerId, const Time& now) const;
    Services& s_;
};
