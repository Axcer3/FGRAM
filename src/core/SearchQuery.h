#pragma once
#include <string>

#include "core/RollNumber.h"


using namespace std;
// What a person typed into a search box, cleaned up once (Q1, Q2). It knows whether it is a
// #tag, an @name or a roll number and scores how well a piece of text matches it, so every
// screen and service matches the same way.
class SearchQuery {
public:
    explicit SearchQuery(const string& raw);

    bool empty() const { return text_.empty(); }
    bool isTag() const { return tag_; }
    bool isMention() const { return mention_; }
    const string& text() const { return text_; }    // lower case, without '#' or '@'
    const RollNumber& roll() const { return roll_; }      // valid when the query is a roll number

    // 0 = no match, 3 = exact, 2 = starts with, 1 = contains (case is ignored).
    int score(const string& candidate) const;

private:
    string text_;
    bool tag_ = false;
    bool mention_ = false;
    RollNumber roll_;
};
