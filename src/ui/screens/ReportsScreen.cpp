#include "ui/screens/ReportsScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"

void ReportsScreen::refresh() {
    list_.clear();
    Services& s = ctx_.services;
    Account* me = ctx_.meAccount();
    if (!me || !me->isAdmin()) {
        list_.add(std::make_unique<EmptyState>("Only an Admin can read the report queue.", Icon::Lock));
        return;
    }
    auto reports = s.reports().all();
    if (reports.empty()) {
        list_.add(std::make_unique<EmptyState>("No reports. reports.txt is empty.", Icon::Check));
        return;
    }
    list_.add(std::make_unique<Label>(std::to_string(reports.size()) + " report(s), newest last - also readable in reports.txt",
                                      LabelStyle::Subtle));
    for (const ReportEntry& r : reports) {
        std::string who = s.users().handleOf(r.reporterId());
        list_.add(std::make_unique<Label>(r.when() + "  " + r.kind() + " #" + std::to_string(r.targetId()) + "  by " + who + ": " +
                                              r.reason(),
                                          LabelStyle::Body),
                  Style::kPad);
        int target = r.targetId();
        if (r.kind() == "post" && s.posts().find(target))
            list_.add(std::make_unique<Button>("Open post #" + std::to_string(target),
                                               [this, target] { ScreenFactory::openPost(ctx_, target); }, ButtonStyle::Secondary),
                      Style::kPad);
        else if (r.kind() == "account" && s.users().byId(target))
            list_.add(std::make_unique<Button>("Open profile", [this, target] { ScreenFactory::openProfile(ctx_, target); },
                                               ButtonStyle::Secondary),
                      Style::kPad);
    }
}

void ReportsScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void ReportsScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
