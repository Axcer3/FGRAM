#pragma once
#include "models/Entity.h"
#include "models/RequestState.h"

// ChatAllowed: "from" has accepted a message request from "to".
enum class Relation { Following = 0, Requested = 1, Blocked = 2, Muted = 3, Restricted = 4, ChatAllowed = 5 };

// One directed edge of the social graph: "followerId <relation> targetId".
class Follow : public Entity {
public:
    Follow() = default;
    Follow(int fromId, int toId, Relation relation) : fromId_(fromId), toId_(toId), relation_(relation) {}

    int typeTag() const override;

    int fromId() const { return fromId_; }
    int toId() const { return toId_; }
    Relation relation() const { return relation_; }
    bool matches(int fromId, int toId, Relation r) const {
        return fromId_ == fromId && toId_ == toId && relation_ == r;
    }

    // --- follow requests (relation Requested) ---------------------------------------
    // The state changes only through these steps; each returns false when the request is
    // no longer pending, so it can never jump back or be answered twice.
    RequestState state() const { return state_; }
    bool isPending() const { return relation_ == Relation::Requested && state_ == RequestState::Pending; }
    bool accept();
    bool decline();

    void write(BinaryWriter& out) const override;
    void read(BinaryReader& in) override;

private:
    int fromId_ = 0;
    int toId_ = 0;
    Relation relation_ = Relation::Following;
    RequestState state_ = RequestState::Pending;
};
