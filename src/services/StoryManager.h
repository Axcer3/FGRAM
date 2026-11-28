#pragma once
#include <string>
#include <vector>

#include "core/Result.h"
#include "models/Highlight.h"
#include "models/Story.h"
#include "services/AccountDataOwner.h"

class Services;

// Stories (S1-S4) and profile highlights (R5), both kept in stories.dat.
class StoryManager : public AccountDataOwner {
public:
    struct Row {                       // one circle in the story row
        int authorId;
        std::vector<Story*> stories;   // oldest first
    };

    explicit StoryManager(Services& s) : s_(s) {}

    Story* add(int authorId, const std::string& image, const std::string& caption);
    Story* find(int storyId) const;
    // S1: the people you follow who have active stories (you first). The row asks each story
    // whether it has been seen; it never keeps that state itself.
    std::vector<Row> rowFor(int viewerId) const;
    std::vector<Story*> activeBy(int authorId, int viewerId) const;

    // R5: highlights - named circles that keep stories after they expire.
    std::vector<Highlight*> highlightsOf(int authorId, int viewerId) const;
    Highlight* findHighlight(int highlightId) const;
    std::vector<Story*> storiesIn(const Highlight& h) const;
    Result addToHighlight(int storyId, int userId, const std::string& title);
    Result removeFromHighlight(int highlightId, int storyId, int userId);

    void markViewed(int storyId, int viewerId);
    std::vector<int> viewersOf(int storyId, int userId) const;    // S4: only the owner may see them
    Result reply(int storyId, int fromId, const std::string& text);  // arrives as a chat message
    Result remove(int storyId, int userId);

    void purgeExpired();               // expired stories no highlight keeps are deleted
    void removeAllFor(int userId) override;
    void save();

private:
    bool mayWatch(int authorId, int viewerId) const;
    bool kept(int storyId) const;      // held by some highlight
    Services& s_;
};
