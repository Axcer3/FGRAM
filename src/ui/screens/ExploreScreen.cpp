
#include "ui/screens/ExploreScreen.h"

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

ExploreScreen::ExploreScreen(AppContext &ctx)
    : Screen(ctx), search_("Search people, societies, #tags and posts")
{
    search_.setMaxLength(60);

    search_.setOnSubmit([this]() {
        remember();
    });
}

void ExploreScreen::remember()
{
    ctx_.services.search().remember(ctx_.me(), search_.text());
    markDirty();
}

bool ExploreScreen::handleBack()
{
    if (!search_.text().empty())
    {
        search_.clear();
        return true;
    }

    return false;
}

void ExploreScreen::addGrid(const std::vector<Post *> &posts, std::size_t limit)
{
    std::vector<int> row;

    for (std::size_t i = 0; i < posts.size() && i < limit; i++)
    {
        row.push_back(posts[i]->id());

        if (row.size() == 3)
        {
            list_.add(std::make_unique<PostGridRow>(ctx_, row));
            row.clear();
        }
    }

    if (!row.empty())
    {
        list_.add(std::make_unique<PostGridRow>(ctx_, row));
    }
}

void ExploreScreen::refresh()
{
    list_.clear();

    Services &s = ctx_.services;
    SearchEngine &search = s.search();

    int me = ctx_.me();
    std::string q = TextUtil::trim(query_);

    // Show default Explore page when search is empty
    if (q.empty())
    {
        Account *acc = ctx_.meAccount();

        // Recent searches
        if (acc && !acc->recentSearches().empty())
        {
            list_.add(std::make_unique<Label>("Recent searches", LabelStyle::Heading));

            for (const std::string &recent : acc->recentSearches())
            {
                list_.add(std::make_unique<RecentSearchRow>(
                    recent,
                    [this, recent]() {
                        search_.setText(recent);
                    },
                    [this, recent]() {
                        ctx_.services.search().forget(ctx_.me(), recent);
                        markDirty();
                    }));
            }

            list_.add(std::make_unique<Button>(
                "Clear all",
                [this]() {
                    ctx_.services.search().forgetAll(ctx_.me());
                    markDirty();
                },
                ButtonStyle::Text), Style::kPad);
        }

        // Pinned notice
        Post *notice = s.feed().pinnedNotice(me);

        if (notice)
        {
            list_.add(std::make_unique<NoticeBanner>(ctx_, notice->id()));
        }

        // Suggested people
        auto people = search.suggestions(me, 4);

        if (!people.empty())
        {
            list_.add(std::make_unique<Label>("Suggested for you", LabelStyle::Heading));

            for (Account *a : people)
            {
                list_.add(std::make_unique<UserRow>(
                    ctx_, a->id(),
                    std::vector<RowAction>{
                        UserRow::followAction(ctx_, a->id())
                    }));
            }
        }

        // Trending tags
        auto tags = s.index().topTags(8);

        if (!tags.empty())
        {
            std::vector<std::string> names;

            for (const auto &tag : tags)
            {
                names.push_back("#" + tag.first);
            }

            list_.add(std::make_unique<Label>("Trending tags", LabelStyle::Heading));

            list_.add(std::make_unique<ChipGroup>(
                names, -1,
                [this, names](int i) {
                    ScreenFactory::openTag(ctx_, names[i]);
                }));
        }

        // Public posts
        auto posts = s.feed().explore(me);

        list_.add(std::make_unique<Label>("Explore", LabelStyle::Heading));

        list_.add(std::make_unique<Button>(
            "Browse societies",
            [this]() {
                ScreenFactory::openSocieties(ctx_);
            },
            ButtonStyle::Secondary), Style::kPad);

        if (posts.empty())
        {
            list_.add(std::make_unique<EmptyState>(
                "Nothing to explore yet.", Icon::Search));
        }

        addGrid(posts, 30);
    }
    else
    {
        // Search for people and societies
        std::vector<std::string> sections;
        std::vector<std::vector<Account *>> groupedPeople;

        auto people = search.people(q, me);

        for (Account *a : people)
        {
            std::string section = a->searchSection();

            int index = -1;

            for (int i = 0; i < (int)sections.size(); i++)
            {
                if (sections[i] == section)
                {
                    index = i;
                    break;
                }
            }

            if (index == -1)
            {
                sections.push_back(section);
                groupedPeople.push_back({});
                index = sections.size() - 1;
            }

            groupedPeople[index].push_back(a);
        }

        // Display people under their respective headings
        for (int i = 0; i < (int)sections.size(); i++)
        {
            list_.add(std::make_unique<Label>(
                sections[i], LabelStyle::Heading));

            for (Account *a : groupedPeople[i])
            {
                std::vector<RowAction> actions;
                std::function<void()> open;

                if (!a->hasMembers())
                {
                    actions.push_back(
                        UserRow::followAction(ctx_, a->id()));
                }
                else
                {
                    int id = a->id();

                    open = [this, id]() {
                        ScreenFactory::openSociety(ctx_, id);
                    };
                }

                list_.add(std::make_unique<UserRow>(
                    ctx_, a->id(), actions, open));
            }
        }

        // Search for tags
        auto tagHits = search.tags(q, 6);

        if (!tagHits.empty())
        {
            std::vector<std::string> names;

            for (const std::string &tag : tagHits)
            {
                names.push_back("#" + tag);
            }

            list_.add(std::make_unique<Label>("Tags", LabelStyle::Heading));

            list_.add(std::make_unique<ChipGroup>(
                names, -1,
                [this, names](int i) {
                    ScreenFactory::openTag(ctx_, names[i]);
                }));
        }

        // Search for posts
        auto posts = search.posts(q, me);

        if (!posts.empty())
        {
            list_.add(std::make_unique<Label>("Posts", LabelStyle::Heading));
            addGrid(posts, 60);
        }

        // No search results
        if (sections.empty() && tagHits.empty() && posts.empty())
        {
            list_.add(std::make_unique<EmptyState>(
                "No results for \"" + q + "\".", Icon::Search));
        }
    }

    list_.add(std::make_unique<Spacer>(20));
}

void ExploreScreen::update(InputState &in)
{
    search_.setBounds(Rect{
        area_.x + Style::kPad,
        area_.y + 8,
        area_.w - 2 * Style::kPad,
        Style::kFieldHeight
    });

    search_.update(in);

    if (search_.text() != query_)
    {
        query_ = search_.text();
        list_.scrollToTop();
        markDirty();
    }

    list_.setBounds(Rect{
        area_.x,
        area_.y + 60,
        area_.w,
        area_.h - 60
    });

    list_.update(in);
}

void ExploreScreen::draw() const
{
    Gfx::fillRect(area_, Theme::instance().background());

    list_.draw();

    Gfx::fillRect(
        Rect{area_.x, area_.y, area_.w, 60},
        Theme::instance().background());

    search_.draw();
}
