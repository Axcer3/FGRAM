#pragma once
#include <functional>
#include <string>

#include "ui/widgets/Widget.h"

// Q3: one remembered search. Tapping it searches again; the x removes just this item.
class RecentSearchRow : public Widget {
public:
    RecentSearchRow(std::string query, std::function<void()> onOpen, std::function<void()> onRemove);

    float preferredHeight(float) const override { return 40; }
    void update(InputState& input) override;
    void draw() const override;

private:
    Rect removeRect() const;
    std::string query_;
    std::function<void()> onOpen_, onRemove_;
};
