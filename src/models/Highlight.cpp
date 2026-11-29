#include "models/Highlight.h"

#include <algorithm>

#include "core/TypeTag.h"

using namespace std;
Highlight::Highlight(int authorId, const string& title) : StoryItem(authorId), title_(title) {}

int Highlight::typeTag() const { return TypeTag::Highlight; }

bool Highlight::holds(int storyId) const {
    return find(storyIds_.begin(), storyIds_.end(), storyId) != storyIds_.end();
}

bool Highlight::add(int storyId) {
    if (storyId <= 0 || holds(storyId)) return false;
    storyIds_.push_back(storyId);
    return true;
}

bool Highlight::remove(int storyId) {
    auto it = find(storyIds_.begin(), storyIds_.end(), storyId);
    if (it == storyIds_.end()) return false;
    storyIds_.erase(it);
    return true;
}

void Highlight::writeExtra(BinaryWriter& out) const { out.writeString(title_).writeInts(storyIds_); }

void Highlight::readExtra(BinaryReader& in) {
    title_ = in.readString();
    storyIds_ = in.readInts();
}
