#pragma once
#include "models/Post.h"
#include "models/Rsvp.h"

// X3: a campus event with a title, a venue and a start time, and going / maybe / can't-go counts.
class EventPost : public Post {
public:
    EventPost() = default;
    EventPost(int authorId, const std::string& title, const std::string& venue, const Time& startsAt)
        : Post(authorId, title), venue_(venue), startsAt_(startsAt) {}

    PostKind kind() const override { return PostKind::Event; }
    std::string kindName() const override { return "Event"; }
    std::string detailLine() const override { return venue_ + "  |  " + startsAt_.format(); }
    std::unique_ptr<Post> clone() const override { return std::make_unique<EventPost>(*this); }
    void forgetUser(int userId) override;
    int typeTag() const override;

    const std::string& venue() const { return venue_; }
    const Time& startsAt() const { return startsAt_; }
    Time happensAt() const override { return startsAt_; }
    bool isOver(const Time& now) const { return startsAt_ < now; }

    // X3: one answer per person, held in the post's own RSVP list. A second click changes the
    // answer instead of adding one; choosing the same answer again takes it back.
    Rsvp answer(int userId, Rsvp choice);        // the answer the person now has
    Rsvp answerOf(int userId) const;
    int count(Rsvp r) const;
    void removeAttendee(int userId);

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string venue_;
    Time startsAt_;
    std::vector<std::pair<int, Rsvp>> rsvps_;
};
