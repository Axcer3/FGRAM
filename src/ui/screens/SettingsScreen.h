#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/ListView.h"

// Screen 11, Settings (T1-T5, X9, A5-A7, D4, D5): appearance, calm mode, window options (the same
// action objects as the shortcuts), privacy, content, account actions, data tools and About.
class SettingsScreen : public Screen {
public:
    explicit SettingsScreen(AppContext& ctx);

    std::string title() const override { return "Settings"; }
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void addButton(const std::string& label, std::function<void()> action, bool danger = false);
    void changePassword();
    void switchAccount();
    void restoreBackup();
    void logout();
    void deleteAccount();
    std::string shortcutsText() const;

    ListView list_;
    ChipGroup reminder_;
    ChipGroup quiet_;
};
