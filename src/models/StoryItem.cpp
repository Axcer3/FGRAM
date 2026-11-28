#include "models/StoryItem.h"

void StoryItem::write(BinaryWriter& out) const {
    out.writeInt(authorId_);
    writeExtra(out);
}

void StoryItem::read(BinaryReader& in) {
    authorId_ = in.readInt();
    readExtra(in);
}
