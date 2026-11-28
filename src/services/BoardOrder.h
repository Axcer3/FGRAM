#pragma once
#include "core/Time.h"
#include "services/FeedOrder.h"

// Order of a campus-board column (screen 10): open items before resolved ones, upcoming
// events before past ones and by start time, everything else newest first. It asks each
// post (resolved(), happensAt()), so it never needs to know which kind of post it holds.
class BoardOrder : public FeedOrder {
public:
    explicit BoardOrder(const Time& now) : now_(now) {}
    bool operator()(const Post* a, const Post* b) const override;
    std::string name() const override { return "Board"; }
    std::unique_ptr<FeedOrder> clone() const override;

private:
    Time now_;
};
