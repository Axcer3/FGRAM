#include "models/Likeable.h"

#include <algorithm>

using namespace std;
bool Likeable::toggleLike(int userId) {
    auto it = find(likes_.begin(), likes_.end(), userId);
    if (it != likes_.end()) {
        likes_.erase(it);
        return false;
    }
    likes_.push_back(userId);
    return true;
}

bool Likeable::likedBy(int userId) const {
    return find(likes_.begin(), likes_.end(), userId) != likes_.end();
}
