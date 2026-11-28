#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/ListView.h"

// Screen 06, profile page (R1): header with counts, highlights (R5), the Posts tab and - on your
// own profile - the Saved tab (P8); accounts that post notices and events list them first.
// userId 0 means "the logged-in person" (the Profile tab).
class ProfileScreen : public Screen {
public:
    ProfileScreen(AppContext& ctx, int userId);

    std::string title() const override;
    bool showBack() const override { return userId_ != 0; }
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    int target() const { return userId_ != 0 ? userId_ : ctx_.me(); }

    int userId_;
    ListView list_;
    ChipGroup tabs_;
    int tab_ = 0;   // 0 Posts, 1 Saved
};
