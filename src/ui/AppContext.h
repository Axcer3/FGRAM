#pragma once
#include <string>

#include "core/Session.h"
#include "services/Services.h"
#include "ui/Navigator.h"

// Handed to every screen and widget: the services (business logic) and the navigator (shell).
class ActionRegistry;

struct AppContext {
    Services& services;
    Navigator& nav;
    std::string newPostKind;   // set by "add story" shortcuts; read by the New Post tab
    const ActionRegistry* actions = nullptr;   // T3: the actions shared by keys and menus

    int me() const { return Session::instance().userId(); }
    Account* meAccount() const { return services.users().current(); }
    bool calm() const {            // X9: like counts and badges are hidden
        Account* a = meAccount();
        return a && a->calmMode();
    }
    bool quiet() const {           // X9: inside the account's quiet hours - no badges, no pop-ups
        Account* a = meAccount();
        return a && a->inQuietHours(Time::now());
    }
};
