#include "services/NewestFirstOrder.h"

bool NewestFirstOrder::operator()(const Post* a, const Post* b) const { return *b < *a; }   // Post::operator<

std::unique_ptr<FeedOrder> NewestFirstOrder::clone() const { return std::make_unique<NewestFirstOrder>(*this); }
