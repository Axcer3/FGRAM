#include "services/SettingsManager.h"

#include "core/Theme.h"
#include "services/Services.h"

void SettingsManager::applyStartupTheme() {
    Theme::instance().setDark(s_.config().get("theme", "light") == "dark");
}

void SettingsManager::applyAccount(const Account& a) {
    Theme::instance().setDark(a.darkTheme());
    s_.config().set("theme", std::string(a.darkTheme() ? "dark" : "light"));
    s_.config().save();
}

bool SettingsManager::darkTheme() const { return Theme::instance().dark(); }

void SettingsManager::setDarkTheme(bool dark) {
    Theme::instance().setDark(dark);
    s_.config().set("theme", std::string(dark ? "dark" : "light"));
    s_.config().save();
    if (Account* me = s_.users().current()) {
        me->setDarkTheme(dark);
        s_.users().save();
    }
    s_.events().activity(s_.users().currentId(), std::string("switched to the ") + (dark ? "dark" : "light") + " theme");
}

int SettingsManager::usageLimitMinutes() const {
    int m = s_.config().getInt("usage.limit", 0);
    return m < 0 ? 0 : m;
}

void SettingsManager::setUsageLimitMinutes(int minutes) {
    s_.config().set("usage.limit", minutes < 0 ? 0 : minutes);
    s_.config().save();
    s_.usage().resetReminder();
}
