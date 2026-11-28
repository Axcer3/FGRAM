#include "ui/screens/ExploreScreen.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/NoticeBanner.h"
#include "ui/widgets/PostGridRow.h"
#include "ui/widgets/RecentSearchRow.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/UserRow.h"

ExploreScreen::ExploreScreen(AppContext &ctx) : Screen(ctx), search_("Search people, societies, #tags and posts")
{
    search_.setMaxLength(60);
    search_.setOnSubmit([this]
                        { remember(); });
}

void ExploreScreen::remember()
{
    ctx_.services.search().remember(ctx_.me(), search_.text());   // Q3
    markDirty();
}

bool ExploreScreen::handleBack()
{
    if (!search_.text().empty())
    { // Esc clears the search first
        search_.clear();
        return true;
    }
    return false;
}

void ExploreScreen::addGrid(const std::vector<Post *> &posts, std::size_t limit)
{
    std::vector<int> row;
    for (std::size_t i = 0; i < posts.size() && i < limit; ++i)
    {
        row.push_back(posts[i]->id());
        if (row.size() == 3)
        {
            list_.add(std::make_unique<PostGridRow>(ctx_, row));
            row.clear();
        }
    }
    if (!row.empty())
        list_.add(std::make_unique<PostGridRow>(ctx_, row));
}

// Screen 03 (F2, Q1-Q4): with an empty box, recent searches, suggested people, trending tags
// and the grid of public posts; while typing, people, societies, tags and posts. Every rule
// lives in SearchEngine - this screen only asks and shows.
void ExploreScreen::refresh()
{
    list_.clear();
    Services &s = ctx_.services;
    SearchEngine &search = s.search();
    int me = ctx_.me();
    std::string q = TextUtil::trim(query_);

    if (q.empty())
    {
        Account *acc = ctx_.meAccount();
        if (acc && !acc->recentSearches().empty())
        {
            list_.add(std::make_unique<Label>("Recent searches", LabelStyle::Heading));
            for (const std::string &recent : acc->recentSearches())
                list_.add(std::make_unique<RecentSearchRow>(
                    recent, [this, recent] { search_.setText(recent); },
                    [this, recent] { ctx_.services.search().forget(ctx_.me(), recent); markDirty(); }));
            list_.add(std::make_unique<Button>("Clear all", [this] {
                ctx_.services.search().forgetAll(ctx_.me());
                markDirty(); }, ButtonStyle::Text), Style::kPad);
        }
        if (Post *notice = s.feed().pinnedNotice(me))
            list_.add(std::make_unique<NoticeBanner>(ctx_, notice->id()));
        auto people = search.suggestions(me, 4);
        if (!people.empty())
        {
            list_.add(std::make_unique<Label>("Suggested for you", LabelStyle::Heading));
            for (Account *a : people)
                list_.add(std::make_unique<UserRow>(ctx_, a->id(), std::vector<RowAction>{UserRow::followAction(ctx_, a->id())}));
        }
        auto tags = s.index().topTags(8);
        if (!tags.empty())
        {
            std::vector<std::string> names;
            for (const auto &t : tags)
                names.push_back("#" + t.first);
            list_.add(std::make_unique<Label>("Trending tags", LabelStyle::Heading));
            list_.add(std::make_unique<ChipGroup>(names, -1, [this, names](int i)
                                                  { ScreenFactory::openTag(ctx_, names[static_cast<std::size_t>(i)]); }));
        }
        auto posts = s.feed().explore(me);
        list_.add(std::make_unique<Label>("Explore", LabelStyle::Heading));
        list_.add(std::make_unique<Button>("Browse societies", [this] { ScreenFactory::openSocieties(ctx_); },
                                           ButtonStyle::Secondary), Style::kPad);
        if (posts.empty())
            list_.add(std::make_unique<EmptyState>("Nothing to explore yet.", Icon::Search));
        addGrid(posts, 30);
    }
    else
    {
        // People and societies come from the same search; each account says which heading it
        // belongs under (searchSection), so the screen never checks account types.
        std::vector<std::string> sections;
        std::vector<std::vector<Account *>> bySection;
        for (Account *a : search.people(q, me))
        {
            auto it = std::find(sections.begin(), sections.end(), a->searchSection());
            if (it == sections.end())
            {
                sections.push_back(a->searchSection());
                bySection.emplace_back();
                it = sections.end() - 1;
            }
            bySection[static_cast<std::size_t>(it - sections.begin())].push_back(a);
        }
        for (std::size_t k = 0; k < sections.size(); ++k)
        {
            list_.add(std::make_unique<Label>(sections[k], LabelStyle::Heading));
            for (Account *a : bySection[k])
            {
                std::vector<RowAction> actions;
                if (!a->hasMembers()) actions.push_back(UserRow::followAction(ctx_, a->id()));
                std::function<void()> open;
                if (a->hasMembers()) open = [this, id = a->id()] { ScreenFactory::openSociety(ctx_, id); };
                list_.add(std::make_unique<UserRow>(ctx_, a->id(), actions, open));
            }
        }
        auto tagHits = search.tags(q, 6);
        if (!tagHits.empty())
        {
            std::vector<std::string> names;
            for (const auto &t : tagHits)
                names.push_back("#" + t);
            list_.add(std::make_unique<Label>("Tags", LabelStyle::Heading));
            list_.add(std::make_unique<ChipGroup>(names, -1, [this, names](int i)
                                                  { ScreenFactory::openTag(ctx_, names[static_cast<std::size_t>(i)]); }));
        }
        auto posts = search.posts(q, me);
        if (!posts.empty())
        {
            list_.add(std::make_unique<Label>("Posts", LabelStyle::Heading));
            addGrid(posts, 60);
        }
        if (sections.empty() && tagHits.empty() && posts.empty())
            list_.add(std::make_unique<EmptyState>("No results for \"" + q + "\".", Icon::Search));
    }
    list_.add(std::make_unique<Spacer>(20));
}

void ExploreScreen::update(InputState &in)
{
    search_.setBounds(Rect{area_.x + Style::kPad, area_.y + 8, area_.w - 2 * Style::kPad, Style::kFieldHeight});
    search_.update(in);
    if (search_.text() != query_)
    {
        query_ = search_.text();
        list_.scrollToTop();
        markDirty();
    }
    list_.setBounds(Rect{area_.x, area_.y + 60, area_.w, area_.h - 60});
    list_.update(in);
}

void ExploreScreen::draw() const
{
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
    Gfx::fillRect(Rect{area_.x, area_.y, area_.w, 60}, Theme::instance().background());
    search_.draw();
}
