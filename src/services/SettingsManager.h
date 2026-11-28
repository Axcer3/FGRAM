#pragma once
#include "core/Result.h"

class Services;
class Account;

// The program-wide settings kept in config.txt: the theme and the usage limit (T1, T5).
// Changing one goes through here, so Theme, the signed-in account and config.txt always agree.
class SettingsManager {
public:
    explicit SettingsManager(Services& s) : s_(s) {}

    void applyStartupTheme();               // config.txt "theme" before anyone logs in
    void applyAccount(const Account& a);    // a person's own theme when they log in or switch
    bool darkTheme() const;
    void setDarkTheme(bool dark);           // the whole program redraws with it in the same frame
    void toggleTheme() { setDarkTheme(!darkTheme()); }

    int usageLimitMinutes() const;          // 0 = no reminder
    void setUsageLimitMinutes(int minutes);

private:
    Services& s_;
};
