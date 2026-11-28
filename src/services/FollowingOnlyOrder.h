#pragma once
#include "services/FeedOrder.h"

// Only posts by accounts the viewer follows (no own posts, no notices), newest first.
class FollowingOnlyOrder : public FeedOrder {
public:
    bool operator()(const Post* a, const Post* b) const override;
    bool keeps(const Post& p, int viewerId, const SocialGraph& g) const override;
    std::string name() const override { return "Following only"; }
    std::unique_ptr<FeedOrder> clone() const override;
};
