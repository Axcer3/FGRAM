#include "models/Follow.h"

#include "core/TypeTag.h"

int Follow::typeTag() const { return TypeTag::Follow; }

bool Follow::accept() {
    if (!isPending()) return false;
    state_ = RequestState::Accepted;
    return true;
}

bool Follow::decline() {
    if (!isPending()) return false;
    state_ = RequestState::Declined;
    return true;
}

void Follow::write(BinaryWriter& out) const {
    out.writeInt(fromId_).writeInt(toId_).writeInt(static_cast<int>(relation_)).writeInt(static_cast<int>(state_));
}

void Follow::read(BinaryReader& in) {
    fromId_ = in.readInt();
    toId_ = in.readInt();
    int r = in.readInt();
    relation_ = (r >= 0 && r <= 5) ? static_cast<Relation>(r) : Relation::Following;
    int st = in.readInt();
    state_ = (st >= 0 && st <= 2) ? static_cast<RequestState>(st) : RequestState::Pending;
}
