#pragma once
#include <vector>

#include "models/Comment.h"

// A comment together with the replies it holds (composition): replies are nodes too, so a
// thread can nest to any depth. Built on demand from the flat comment records.
struct CommentNode {
    Comment* comment = nullptr;
    int depth = 0;                       // 0 = top-level comment
    std::vector<CommentNode> replies;    // direct replies, oldest first
    int totalReplies() const {           // replies at every level below this one
        int n = 0;
        for (const auto& r : replies) n += 1 + r.totalReplies();
        return n;
    }
};
