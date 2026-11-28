#pragma once
#include "services/FeedOrder.h"

// Newest first, using the comparison operator of the post classes (F1).
class NewestFirstOrder : public FeedOrder {
public:
    bool operator()(const Post* a, const Post* b) const override;
    std::string name() const override { return "Newest"; }
    std::unique_ptr<FeedOrder> clone() const override;
};
