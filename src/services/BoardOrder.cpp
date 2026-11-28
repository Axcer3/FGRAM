#include "services/BoardOrder.h"

bool BoardOrder::operator()(const Post* a, const Post* b) const {
    if (a->resolved() != b->resolved()) return !a->resolved();
    Time ta = a->happensAt(), tb = b->happensAt();
    if (ta.isSet() && tb.isSet()) {
        bool pastA = ta < now_, pastB = tb < now_;
        if (pastA != pastB) return !pastA;
        if (ta != tb) return ta < tb;
    }
    return *b < *a;
}

std::unique_ptr<FeedOrder> BoardOrder::clone() const { return std::make_unique<BoardOrder>(*this); }
