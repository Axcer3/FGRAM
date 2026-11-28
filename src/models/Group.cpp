#include "models/Group.h"

#include <algorithm>

Group::Group(std::string name, int ownerId) : name_(std::move(name)), ownerId_(ownerId) {}

bool Group::contains(int id) const { return std::find(ids_.begin(), ids_.end(), id) != ids_.end(); }

bool Group::addId(int id) {
    if (id <= 0 || contains(id)) return false;
    ids_.push_back(id);
    return true;
}

bool Group::removeId(int id) {
    auto it = std::find(ids_.begin(), ids_.end(), id);
    if (it == ids_.end()) return false;
    ids_.erase(it);
    return true;
}

void Group::write(BinaryWriter& out) const {
    out.writeString(name_).writeInt(ownerId_).writeInts(ids_);
    writeExtra(out);
}

void Group::read(BinaryReader& in) {
    name_ = in.readString();
    ownerId_ = in.readInt();
    ids_ = in.readInts();
    readExtra(in);
}
