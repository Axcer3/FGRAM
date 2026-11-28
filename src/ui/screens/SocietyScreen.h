#pragma once

#include "core/Result.h"
#include "ui/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ListView.h"

// Screen 12: a society account with its members, committee and next event (X5).
class SocietyScreen : public Screen {
public:
    SocietyScreen(AppContext& ctx, int societyId);

    std::string title() const override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void toggleMembership();
    void show(const Result& r);

    int societyId_;
    ListView list_;
    Button joinLeaveButton_;
    Button membersButton_;
    bool member_ = false;
    bool showMembers_ = true;
};
