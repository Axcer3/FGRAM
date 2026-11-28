#include "services/StoryManager.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "services/Services.h"

void StoryManager::save() {
    s_.storyRepo().markChanged();   // the file layer writes it now and again on exit
    s_.saveChanged();
}

// Stories follow the account's visibility rule: private accounts show them only to approved
// followers, blocked people never; the story row also leaves out muted accounts.
bool StoryManager::mayWatch(int authorId, int viewerId) const {
    Account* author = s_.users().byId(authorId);
    return author && author->contentVisibleTo(viewerId, s_.follows());
}

Story* StoryManager::add(int authorId, const std::string& image, const std::string& caption) {
    if (!s_.users().byId(authorId) || image.empty()) return nullptr;
    StoryItem* item = s_.storyRepo().add(std::make_unique<Story>(authorId, image, TextUtil::truncate(caption, 120)));
    s_.events().activity(authorId, "added a story");
    save();
    return item->asStory();
}

Story* StoryManager::find(int storyId) const {
    StoryItem* item = s_.storyRepo().find(storyId);
    return item ? item->asStory() : nullptr;
}

Highlight* StoryManager::findHighlight(int highlightId) const {
    StoryItem* item = s_.storyRepo().find(highlightId);
    return item ? item->asHighlight() : nullptr;
}

std::vector<Story*> StoryManager::activeBy(int authorId, int viewerId) const {
    std::vector<Story*> out;
    if (!mayWatch(authorId, viewerId)) return out;
    Time now = Time::now();
    for (const auto& item : s_.storyRepo().items())
        if (Story* st = item->asStory())
            if (st->authorId() == authorId && st->isActive(now)) out.push_back(st);
    std::sort(out.begin(), out.end(), [](const Story* a, const Story* b) { return a->createdAt() < b->createdAt(); });
    return out;
}

std::vector<StoryManager::Row> StoryManager::rowFor(int viewerId) const {
    std::vector<Row> rows;
    auto own = activeBy(viewerId, viewerId);
    if (!own.empty()) rows.push_back({viewerId, own});
    std::vector<Row> others;
    for (int id : s_.follows().following(viewerId)) {
        Account* a = s_.users().byId(id);
        if (!a || !a->feedShows(viewerId, s_.follows())) continue;
        auto list = activeBy(id, viewerId);
        if (!list.empty()) others.push_back({id, list});
    }
    auto allSeen = [viewerId](const Row& r) {
        return std::all_of(r.stories.begin(), r.stories.end(), [&](const Story* s) { return s->seenBy(viewerId); });
    };
    std::stable_sort(others.begin(), others.end(), [&](const Row& a, const Row& b) { return !allSeen(a) && allSeen(b); });
    rows.insert(rows.end(), others.begin(), others.end());
    return rows;
}

std::vector<Highlight*> StoryManager::highlightsOf(int authorId, int viewerId) const {
    std::vector<Highlight*> out;
    if (!mayWatch(authorId, viewerId)) return out;
    for (const auto& item : s_.storyRepo().items())
        if (Highlight* h = item->asHighlight())
            if (h->authorId() == authorId && !storiesIn(*h).empty()) out.push_back(h);
    return out;
}

std::vector<Story*> StoryManager::storiesIn(const Highlight& h) const {
    std::vector<Story*> out;
    for (int id : h.storyIds())
        if (Story* st = find(id)) out.push_back(st);
    return out;
}

bool StoryManager::kept(int storyId) const {
    for (const auto& item : s_.storyRepo().items())
        if (Highlight* h = item->asHighlight())
            if (h->holds(storyId)) return true;
    return false;
}

Result StoryManager::addToHighlight(int storyId, int userId, const std::string& title) {
    Story* st = find(storyId);
    if (!st || st->authorId() != userId) return Result::failure("Story not found.");
    std::string t = TextUtil::trim(title);
    if (t.empty() || t.size() > Highlight::kMaxTitle) return Result::failure("Highlight name: 1-20 characters.");
    Highlight* target = nullptr;
    for (const auto& item : s_.storyRepo().items())
        if (Highlight* h = item->asHighlight())
            if (h->authorId() == userId && TextUtil::lower(h->title()) == TextUtil::lower(t)) target = h;
    if (!target) target = s_.storyRepo().add(std::make_unique<Highlight>(userId, t))->asHighlight();
    if (!target->add(storyId)) return Result::failure("Already in \"" + target->title() + "\".");
    s_.events().activity(userId, "added a story to highlight " + target->title());
    save();
    return Result::success("Added to highlight \"" + target->title() + "\".");
}

Result StoryManager::removeFromHighlight(int highlightId, int storyId, int userId) {
    Highlight* h = findHighlight(highlightId);
    if (!h || h->authorId() != userId || !h->remove(storyId)) return Result::failure("Not in this highlight.");
    if (h->empty()) s_.storyRepo().remove(highlightId);
    save();
    purgeExpired();
    return Result::success("Removed from the highlight.");
}

void StoryManager::markViewed(int storyId, int viewerId) {
    Story* st = find(storyId);
    if (st && mayWatch(st->authorId(), viewerId) && st->markViewed(viewerId)) save();
}

std::vector<int> StoryManager::viewersOf(int storyId, int userId) const {
    Story* st = find(storyId);
    if (!st || st->authorId() != userId) return {};
    std::vector<int> out;
    for (int id : st->viewers())
        if (s_.users().visibleTo(userId, id)) out.push_back(id);
    return out;
}

Result StoryManager::reply(int storyId, int fromId, const std::string& text) {
    return s_.messages().sendStoryReply(fromId, storyId, text);   // S4: one more kind of message
}

Result StoryManager::remove(int storyId, int userId) {
    Story* st = find(storyId);
    if (!st || st->authorId() != userId) return Result::failure("Story not found.");
    std::string image = st->image();
    s_.storyRepo().remove(storyId);
    std::vector<int> emptied;
    for (const auto& item : s_.storyRepo().items())
        if (Highlight* h = item->asHighlight())
            if (h->remove(storyId) && h->empty()) emptied.push_back(h->id());
    for (int id : emptied) s_.storyRepo().remove(id);
    s_.removeUnusedImages({image});
    save();
    return Result::success("Story deleted.");
}

// S3: the clock removes stories 24 hours after they were posted - unless a highlight keeps them.
void StoryManager::purgeExpired() {
    Time now = Time::now();
    std::vector<int> gone;
    std::vector<std::string> images;
    for (const auto& item : s_.storyRepo().items())
        if (Story* st = item->asStory())
            if (!st->isActive(now) && !kept(st->id())) {
                gone.push_back(st->id());
                images.push_back(st->image());
            }
    if (gone.empty()) return;
    for (int id : gone) s_.storyRepo().remove(id);
    s_.removeUnusedImages(images);
    save();
}

void StoryManager::removeAllFor(int userId) {
    std::vector<std::string> images;
    for (const auto& item : s_.storyRepo().items())
        if (Story* st = item->asStory())
            if (st->authorId() == userId) images.push_back(st->image());
    s_.storyRepo().removeIf([&](const StoryItem& i) { return i.authorId() == userId; });
    s_.removeUnusedImages(images);
    save();
}
