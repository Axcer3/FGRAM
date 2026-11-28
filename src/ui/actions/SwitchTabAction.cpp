#include "ui/actions/SwitchTabAction.h"

std::string SwitchTabAction::name() const {
    static const char* const names[5] = {"Home", "Explore", "New post", "Notifications", "Profile"};
    return std::string("Go to ") + names[tab_ < 0 || tab_ > 4 ? 0 : tab_];
}
