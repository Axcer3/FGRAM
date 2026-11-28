#pragma once
#include <memory>
#include <string>

#include "models/Post.h"
#include "models/SocialGraph.h"

// F4: the order of a feed is a small swappable object - a functor. The feed holds whichever
// order it was given and calls it, so a new order never changes the feed itself.
// keeps() lets an order also choose which posts belong ("following only").
class FeedOrder {
public:
    virtual ~FeedOrder() = default;
    virtual bool operator()(const Post* a, const Post* b) const = 0;   // true when a comes first
    virtual bool keeps(const Post&, int /*viewerId*/, const SocialGraph&) const { return true; }
    virtual std::string name() const = 0;
    virtual std::unique_ptr<FeedOrder> clone() const = 0;
};
