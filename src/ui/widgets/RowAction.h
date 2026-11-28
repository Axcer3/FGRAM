#pragma once
#include <functional>
#include <string>

#include "ui/widgets/Button.h"

struct RowAction {
    std::string label;
    ButtonStyle style = ButtonStyle::Secondary;
    std::function<void()> action;
};
