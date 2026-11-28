#include "models/Profile.h"

Profile::Profile(const Account& account, std::vector<const Post*> posts, int followers, int following)
    : account_(account), posts_(std::move(posts)), followers_(followers), following_(following) {}

int Profile::likesReceived() const {
    int n = 0;
    for (const Post* p : posts_) n += p->likeCount();
    return n;
}

int Profile::pinnedCount() const {
    int n = 0;
    for (const Post* p : posts_)
        if (p->pinned()) ++n;
    return n;
}
