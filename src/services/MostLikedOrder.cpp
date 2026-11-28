#include "services/MostLikedOrder.h"

bool MostLikedOrder::operator()(const Post* a, const Post* b) const {
    if (a->likeCount() != b->likeCount()) return a->likeCount() > b->likeCount();
    return *b < *a;
}

std::unique_ptr<FeedOrder> MostLikedOrder::clone() const { return std::make_unique<MostLikedOrder>(*this); }
