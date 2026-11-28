#pragma once

// The questions the visibility rule needs about the follow graph. FollowManager answers
// them; Account only knows this interface, so the model layer never includes a manager.
class SocialGraph {
public:
    virtual ~SocialGraph() = default;
    virtual bool isFollowing(int from, int to) const = 0;
    virtual bool blockedEither(int a, int b) const = 0;
    virtual bool isMuted(int from, int to) const = 0;
    virtual bool isRestricted(int from, int to) const = 0;
};
