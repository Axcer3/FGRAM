#pragma once
#include <memory>

#include "services/FeedOrder.h"
#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/FeedView.h"

// Screen 02, Home tab (F1, F4, F5, X2, S1): the story row, the pinned notice, the order chips
// and the feed. The feed holds whichever FeedOrder it was given (Newest, Most liked,
// Following only) and calls it; choosing a chip only swaps the order object.
class HomeScreen : public Screen {
public:
    explicit HomeScreen(AppContext& ctx);

    std::string title() const override { return "FASTagram"; }
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    FeedView feed_;
    ChipGroup sort_;
    std::unique_ptr<FeedOrder> order_;
};
