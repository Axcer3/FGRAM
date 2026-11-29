#include "ui/widgets/ChipGroup.h"
#include "ui/Gfx.h"
#include "ui/Style.h"
using namespace std;

constexpr float kChipH = 32, kGap = 8;

ChipGroup::ChipGroup(vector<string> items, int selected, function<void(int)> onChange)
    : items_(move(items)), selected_(selected), onChange_(move(onChange)) {}

vector<Rect> ChipGroup::layout(float ox, float oy, float width, float &total) const
{
    vector<Rect> out;
    float x = ox + Style::kPad, y = oy + 4, right = ox + width - Style::kPad;

    for (int i = 0; i < (int)items_.size(); i++)
    {
        float w = Gfx::textWidth(items_[i], Style::kFontSmall + 1) + 26;
        if (x + w > right && x > ox + Style::kPad)
        {
            x = ox + Style::kPad;
            y += kChipH + kGap;
        }
        out.push_back(Rect{x, y, w, kChipH});
        x += w + kGap;
    }

    total = (y - oy) + kChipH + 4 + 4;
    return out;
}

float ChipGroup::preferredHeight(float width) const
{
    float h = 0;
    layout(0, 0, width, h);
    return h;
}

void ChipGroup::update(InputState &in)
{
    if (!enabled_)
        return;
    float h = 0;
    vector<Rect> rects = layout(bounds_.x, bounds_.y, bounds_.w, h);
    for (int i = 0; i < (int)rects.size(); i++)
    {
        if (in.clickIn(rects[i]))
        {
            selected_ = i;
            if (onChange_)
                onChange_(selected_);
            return;
        }
    }
}

void ChipGroup::draw() const
{
    Theme &t = Theme::instance();
    float h = 0;
    vector<Rect> rects = layout(bounds_.x, bounds_.y, bounds_.w, h);
    for (int i = 0; i < (int)rects.size(); i++)
    {
        bool on = i == selected_;
        Gfx::fillRound(rects[i], kChipH / 2, on ? t.accent() : t.surfaceAlt());
        Gfx::textIn(rects[i], items_[i], Style::kFontSmall + 1, on ? t.accentText() : t.text(), Align::Center, on);
    }
}   