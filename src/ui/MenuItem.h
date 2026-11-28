#pragma once
#include <functional>
#include <string>

struct MenuItem {
    std::string label;
    bool danger = false;
    std::function<void()> action;
};
