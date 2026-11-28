#pragma once
#include <string>

// One search result with how well it matched (Q1). Results are ordered with the comparison
// operators of this value class: a better score first, then alphabetically.
class SearchHit {
public:
    SearchHit(int id, int score, std::string name) : id_(id), score_(score), name_(std::move(name)) {}

    int id() const { return id_; }
    int score() const { return score_; }
    const std::string& name() const { return name_; }

    friend bool operator<(const SearchHit& a, const SearchHit& b);    // "comes before"
    friend bool operator==(const SearchHit& a, const SearchHit& b);   // same thing found

private:
    int id_;
    int score_;
    std::string name_;
};
