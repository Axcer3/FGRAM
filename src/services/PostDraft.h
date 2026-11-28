#pragma once
#include <string>
#include <vector>

#include "core/FilterStack.h"
#include "core/Time.h"

// What the New Post screen collected (C1). It is plain data: the screen fills it in and
// hands it to PostFactory, which alone decides which class the new post is.
struct PostDraft {
    std::string kind;                    // "Photo", "Carousel", "Text", "Poll", "Notice", "Event", "Lost & Found", "Capsule"
    int authorId = 0;
    std::string caption;
    std::vector<std::string> images;     // stored picture names
    FilterStack filters;
    int textSeed = 0;                    // text card colour
    std::vector<std::string> options;    // poll
    std::string venue;                   // event
    Time startsAt;                       // event
    std::string item, location;          // lost & found
    bool lost = true;
    std::string audience;                // notice
    bool urgent = false;
    Time unlockAt;                       // time capsule
    bool saveAsDraft = false;            // C5
    Time scheduledAt;                    // P10 (not set = now)
};
