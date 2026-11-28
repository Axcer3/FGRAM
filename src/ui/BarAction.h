#pragma once
#include <functional>
#include <string>

#include "ui/Gfx.h"

// An icon button on the right side of the top bar.
struct BarAction {
    BarAction(Icon i, std::function<void()> a, int b = 0, std::string t = "")
        : icon(i), action(std::move(a)), badge(b), tip(std::move(t)) {}

    Icon icon;
    std::function<void()> action;
    int badge = 0;
    std::string tip;   // tooltip; the icon's name when empty
};
