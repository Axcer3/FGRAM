#include "core/SearchHit.h"

bool operator<(const SearchHit& a, const SearchHit& b) {
    if (a.score_ != b.score_) return a.score_ > b.score_;
    return a.name_ < b.name_;
}

bool operator==(const SearchHit& a, const SearchHit& b) { return a.id_ == b.id_; }
