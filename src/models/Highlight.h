#pragma once
#include <string>
#include <vector>

#include "models/StoryItem.h"

// R5: a named circle on the profile that keeps stories after they expire. It holds story Ids
// (aggregation) - never copies of the pictures - and is stored with the stories in stories.dat.
class Highlight : public StoryItem {
public:
    static constexpr std::size_t kMaxTitle = 20;

    Highlight() = default;
    Highlight(int authorId, const std::string& title);

    int typeTag() const override;
    Highlight* asHighlight() override { return this; }

    const std::string& title() const { return title_; }
    const std::vector<int>& storyIds() const { return storyIds_; }
    bool add(int storyId);          // false if already inside
    bool remove(int storyId);
    bool holds(int storyId) const;
    bool empty() const { return storyIds_.empty(); }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string title_;
    std::vector<int> storyIds_;
};
