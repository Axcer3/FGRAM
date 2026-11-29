#pragma once
#include <functional>
#include <string>
#include <vector>

#include "ui/widgets/Widget.h"

using namespace std;
// Row(s) of selectable chips; wraps onto more lines when the width runs out.
// Used for tabs, sort order, post types, filters and time choices.
class ChipGroup : public Widget {
public:
    ChipGroup(vector<string> items, int selected, function<void(int)> onChange);

    int selected() const { return selected_; }
    void select(int i) { selected_ = i; }
    void setItems(vector<string> items) { items_ = move(items); }

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    vector<Rect> layout(float originX, float originY, float width, float& totalHeight) const;

    vector<string> items_;
    int selected_;
    function<void(int)> onChange_;
};
