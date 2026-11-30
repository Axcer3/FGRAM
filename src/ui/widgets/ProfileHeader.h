#pragma once
#include <memory>
#include <string>
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Widget.h"

using namespace std;
// Top of a profile page (R1): avatar, counts, name, bio, badges and streak (X8), and the buttons
// that fit the relationship (Edit profile / Saved / Archive / Drafts for you, Follow / Message for others).
// Counts are read once when the header is built; the screen rebuilds it after any change.
class ProfileHeader : public Widget {
public:
    ProfileHeader(AppContext& ctx, int userId);

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    struct Stat {
        string label;
        int value;
        bool tappable;
    };
    Rect statRect(size_t i) const;
    void placeButtons();
    void addButton(const string& label, function<void()> fn, ButtonStyle style, int row);

    AppContext& ctx_;
    int userId_;
    bool mine_ = false;
    bool canView_ = true;
    vector<Stat> stats_;
    vector<string> badges_;
    vector<unique_ptr<Button>> buttons_;
    vector<int> rowOf_;
    int rows_ = 0;
    int streak_ = 0;
};
