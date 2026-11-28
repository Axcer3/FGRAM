
#include "ui/screens/SocietiesScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/UserRow.h"

SocietiesScreen::SocietiesScreen(AppContext& ctx)
    : Screen(ctx) {
}

std::string SocietiesScreen::title() const {
    return "Societies";
}

void SocietiesScreen::refresh() {
    list_.clear();

    std::vector<Account*> accounts = ctx_.services.users().all();
    bool found = false;

    list_.add(std::make_unique<Label>(
        "Campus societies", LabelStyle::Heading));

    for (Account* society : accounts) {
        if (!society->hasMembers() || !society->visibleTo(ctx_.me(), ctx_.services.follows()))
            continue;

        found = true;

        list_.add(std::make_unique<UserRow>(
            ctx_,
            society->id(),
            std::vector<RowAction>{},
            [this, id = society->id()] {
                ScreenFactory::openSociety(ctx_, id);
            }));
    }

    if (!found) {
        list_.add(std::make_unique<EmptyState>(
            "No societies available yet."));
    }
}

void SocietiesScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void SocietiesScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
