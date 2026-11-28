#include "services/FollowingOnlyOrder.h"

bool FollowingOnlyOrder::operator()(const Post* a, const Post* b) const { return *b < *a; }

bool FollowingOnlyOrder::keeps(const Post& p, int viewerId, const SocialGraph& g) const {
    return p.authorId() != viewerId && g.isFollowing(viewerId, p.authorId());
}

std::unique_ptr<FeedOrder> FollowingOnlyOrder::clone() const { return std::make_unique<FollowingOnlyOrder>(*this); }
