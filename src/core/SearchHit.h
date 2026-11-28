#pragma once
#include <string>

using namespace std;
class SearchHit {
public:
    SearchHit(int id, int score, string name) : id_(id), score_(score), name_(move(name)) {}

    int id() const { return id_; }
    int score() const { return score_; }
    const string& name() const { return name_; }

    friend bool operator<(const SearchHit& a, const SearchHit& b);    // "comes before"
    friend bool operator==(const SearchHit& a, const SearchHit& b);   // same thing found

private:
    int id_;
    int score_;
    string name_;
};
