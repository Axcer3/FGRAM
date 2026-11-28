#pragma once
#include <string>

#include "models/Entity.h"

class Story;
class Highlight;

// Abstract record of stories.dat. Two kinds share the file: a Story (a picture that expires
// after 24 hours) and a Highlight (a named circle on the profile that holds story Ids, R5).
class StoryItem : public Entity {
public:
    StoryItem() = default;
    explicit StoryItem(int authorId) : authorId_(authorId) {}

    int authorId() const { return authorId_; }
    virtual bool usesImage(const std::string&) const { return false; }

    // The manager reaches the concrete kind through these instead of a cast.
    virtual Story* asStory() { return nullptr; }
    virtual Highlight* asHighlight() { return nullptr; }

    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const = 0;
    virtual void readExtra(BinaryReader&) = 0;

private:
    int authorId_ = 0;
};
