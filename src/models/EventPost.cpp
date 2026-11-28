#include "models/EventPost.h"

#include <algorithm>

#include "core/TypeTag.h"

int EventPost::typeTag() const { return TypeTag::EventPost; }

Rsvp EventPost::answer(int userId, Rsvp choice) {
    for (auto it = rsvps_.begin(); it != rsvps_.end(); ++it)
        if (it->first == userId) {
            if (it->second == choice || choice == Rsvp::None) {   // same answer again: take it back
                rsvps_.erase(it);
                return Rsvp::None;
            }
            it->second = choice;   // changes the answer, never adds a second one
            return choice;
        }
    if (choice != Rsvp::None) rsvps_.push_back({userId, choice});
    return choice;
}

Rsvp EventPost::answerOf(int userId) const {
    for (const auto& r : rsvps_)
        if (r.first == userId) return r.second;
    return Rsvp::None;
}

int EventPost::count(Rsvp r) const {
    int n = 0;
    for (const auto& x : rsvps_)
        if (x.second == r) ++n;
    return n;
}

void EventPost::removeAttendee(int userId) { answer(userId, Rsvp::None); }

void EventPost::writeExtra(BinaryWriter& out) const {
    out.writeString(venue_).writeTime(startsAt_).writeInt(static_cast<int>(rsvps_.size()));
    for (const auto& r : rsvps_) out.writeInt(r.first).writeInt(static_cast<int>(r.second));
}

void EventPost::readExtra(BinaryReader& in) {
    venue_ = in.readString();
    startsAt_ = in.readTime();
    rsvps_.clear();
    int n = in.readInt();
    for (int i = 0; i < n && in.good(); ++i) {
        int user = in.readInt();
        int a = in.readInt();
        if (a >= 1 && a <= 3) rsvps_.push_back({user, static_cast<Rsvp>(a)});
    }
}

void EventPost::forgetUser(int userId) {
    Post::forgetUser(userId);
    removeAttendee(userId);
}
