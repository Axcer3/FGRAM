#include "models/Group.h"

using namespace std;

Group::Group(string name, int ownerId) : name_(move(name)), ownerId_(ownerId) {}

bool Group::contains(int id) const {
    for (int x : ids_)
        if (x == id) return true;
    return false;
}

bool Group::addId(int id) {
    if (id <= 0 || contains(id)) return false;
    ids_.push_back(id);
    return true;
}

bool Group::removeId(int id) {
    for (auto it = ids_.begin(); it != ids_.end(); ++it) {
        if (*it == id) {
            ids_.erase(it);
            return true;
        }
    }
    return false;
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