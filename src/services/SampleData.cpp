#include "services/SampleData.h"

#include "services/PostDraft.h"
#include "services/Services.h"

void SampleData::seed(Services& s) {
    const std::string pw = "password1";
    s.users().signUp("Student", "alice", "Alice Khan", pw, "k22-4001");
    s.users().signUp("Student", "bilal", "Bilal Ahmed", pw, "i23-0123");
    s.users().signUp("Student", "sara", "Sara Malik", pw, "l21-5566");
    s.users().signUp("Faculty", "drahmed", "Dr. Ahmed Raza", pw, "Computer Science");
    s.users().signUp("Society", "acm_fast", "ACM FAST", pw, "Technology");

    Account* alice = s.users().byUsername("alice");
    Account* bilal = s.users().byUsername("bilal");
    Account* sara = s.users().byUsername("sara");
    Account* ahmed = s.users().byUsername("drahmed");
    Account* acm = s.users().byUsername("acm_fast");
    if (!alice || !bilal || !sara || !ahmed || !acm) return;
    alice->setBio("BS(CS) - coffee, code and campus sunsets.");
    bilal->setBio("Photography society member. #fastnuces");
    sara->setBio("Private account - request to follow.");
    sara->setPrivate(true);
    s.users().save();

    s.follows().follow(alice->id(), bilal->id());
    s.follows().follow(alice->id(), ahmed->id());
    s.follows().follow(alice->id(), acm->id());
    s.follows().follow(bilal->id(), alice->id());
    s.follows().follow(bilal->id(), acm->id());
    s.follows().follow(alice->id(), sara->id());   // sara is private: this becomes a request
    s.follows().accept(sara->id(), alice->id());
    s.follows().follow(sara->id(), alice->id());

    // Sample posts go through PostFactory like every other post (C1).
    Time now = Time::now();
    auto make = [&](PostDraft d, long long minutesAgo) {
        Post* p = nullptr;
        s.posts().create(d, &p);
        if (p) p->setCreatedAt(now.plusMinutes(-minutesAgo));
        return p;
    };
    auto draft = [](const std::string& kind, int author, const std::string& caption) {
        PostDraft d;
        d.kind = kind;
        d.authorId = author;
        d.caption = caption;
        return d;
    };
    PostDraft d = draft("Photo", bilal->id(), "Sunset over the cricket ground #fastnuces #sunset");
    d.images = {"gen:3"};
    Post* sunset = make(d, 180);
    d = draft("Carousel", bilal->id(), "Orientation week highlights #fastnuces");
    d.images = {"gen:5", "gen:8", "gen:11"};
    make(d, 600);
    d = draft("Poll", alice->id(), "Best place to study on campus? #fastnuces");
    d.options = {"Library", "Cafeteria", "CS lawn", "Lab"};
    Post* poll = make(d, 90);
    d = draft("Text", alice->id(), "Finished my OOP semester project. FASTagram, here we come! #oop #cpp");
    d.textSeed = 4;
    make(d, 40);
    d = draft("Event", acm->id(), "Hackathon 2026 kick-off #hackathon");
    d.venue = "Main Auditorium";
    d.startsAt = now.plusDays(2);
    make(d, 300);
    d = draft("Notice", ahmed->id(), "Midterm viva schedule is on the notice board. Check your slot. #cs");
    d.audience = "BS(CS) Sem 3";
    d.urgent = true;
    make(d, 120);
    d = draft("Lost & Found", sara->id(), "Blue water bottle left near the lab.");
    d.item = "Water bottle";
    d.location = "CS Lab 2";
    make(d, 200);
    d = draft("Photo", bilal->id(), "Street food after class #foodie");
    d.images = {"gen:14"};
    make(d, 1500);

    if (sunset) {
        s.posts().toggleLike(sunset->id(), alice->id());
        s.posts().toggleLike(sunset->id(), sara->id());
        s.comments().add(sunset->id(), alice->id(), 0, "This is stunning! Which lens?");
    }
    if (poll) {
        s.posts().vote(poll->id(), bilal->id(), 0);
        s.posts().vote(poll->id(), alice->id(), 2);
        s.comments().add(poll->id(), bilal->id(), 0, "Library, obviously. #quiet");
    }
    s.stories().add(bilal->id(), "gen:20", "Golden hour again");
    s.stories().add(acm->id(), "gen:22", "Hackathon registrations open!");
    s.messages().sendText(bilal->id(), alice->id(), "Hey! Did you finish the OOP assignment?");
    s.groups().create("DSA Revision", "CS2001", alice->id());
    for (StudyGroup* g : s.groups().forUser(alice->id())) {
        s.groups().join(g->id(), bilal->id());
        s.groups().post(g->id(), alice->id(), "Meeting tomorrow 3pm in the library. Bring your notes.");
    }
    s.groups().joinSociety(acm->id(), bilal->id());   // the first member is president
    s.groups().joinSociety(acm->id(), alice->id());
    s.groups().setCommittee(acm->id(), bilal->id(), alice->id(), true);
    s.saveAll();
}
