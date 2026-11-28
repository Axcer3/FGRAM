#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ListView.h"

// I5: the Admin's report queue. It only reads ReportLog::all() (reports.txt); a report about a
// post opens that post, where the Admin may delete it through the usual permission check.
class ReportsScreen : public Screen {
public:
    explicit ReportsScreen(AppContext& ctx) : Screen(ctx) {}

    std::string title() const override { return "Reports queue"; }
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    ListView list_;
};
