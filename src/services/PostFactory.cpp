#include "services/PostFactory.h"

#include "core/TextUtil.h"
#include "models/CarouselPost.h"
#include "models/EventPost.h"
#include "models/LostFoundPost.h"
#include "models/NoticePost.h"
#include "models/PhotoPost.h"
#include "models/PollPost.h"
#include "models/TextPost.h"
#include "models/TimeCapsulePost.h"

const std::vector<std::string>& PostFactory::kinds() {
    static const std::vector<std::string> k = {"Photo", "Carousel", "Text", "Poll", "Event", "Notice", "Lost & Found", "Capsule"};
    return k;
}

std::unique_ptr<Post> PostFactory::create(const PostDraft& d, std::string& error) {
    std::string caption = TextUtil::trim(d.caption);
    std::unique_ptr<Post> post;
    error.clear();
    if (d.kind == "Photo") {
        if (d.images.empty()) error = "Pick a picture first.";
        else post = std::make_unique<PhotoPost>(d.authorId, caption, d.images.front());
    } else if (d.kind == "Carousel") {
        error = CarouselPost::check(d.images);
        if (error.empty()) post = std::make_unique<CarouselPost>(d.authorId, caption, d.images);
    } else if (d.kind == "Text") {
        error = TextPost::check(caption);
        if (error.empty()) post = std::make_unique<TextPost>(d.authorId, caption, d.textSeed);
    } else if (d.kind == "Poll") {
        std::vector<std::string> opts;
        for (const auto& o : d.options)
            if (!TextUtil::trim(o).empty()) opts.push_back(TextUtil::trim(o));
        error = PollPost::check(caption, opts);
        if (error.empty()) post = std::make_unique<PollPost>(d.authorId, caption, opts);
    } else if (d.kind == "Capsule") {
        if (d.images.empty()) error = "Pick a picture for the capsule.";
        else post = std::make_unique<TimeCapsulePost>(d.authorId, caption, d.images.front(), d.unlockAt);
    } else if (d.kind == "Lost & Found") {
        if (TextUtil::trim(d.item).empty() || caption.empty()) error = "Describe the item and what happened.";
        else post = std::make_unique<LostFoundPost>(d.authorId, caption, TextUtil::trim(d.item), TextUtil::trim(d.location), d.lost);
    } else if (d.kind == "Notice") {
        if (caption.empty()) error = "Write the notice.";
        else post = std::make_unique<NoticePost>(d.authorId, caption, TextUtil::trim(d.audience), d.urgent);
    } else if (d.kind == "Event") {
        if (caption.empty() || TextUtil::trim(d.venue).empty()) error = "An event needs a title and a venue.";
        else post = std::make_unique<EventPost>(d.authorId, caption, TextUtil::trim(d.venue), d.startsAt);
    } else {
        error = "Unknown kind of post.";
    }
    if (!post) return nullptr;
    if (d.kind == "Photo" || d.kind == "Carousel") post->setFilters(d.filters);
    if (d.kind != "Capsule") {   // a capsule has its own unlock time instead
        if (d.saveAsDraft) post->setDraft(true);
        else if (d.scheduledAt.isSet()) post->setScheduledAt(d.scheduledAt);
    }
    return post;
}
