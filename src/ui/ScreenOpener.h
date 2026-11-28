#pragma once
#include "models/NotificationOpener.h"
#include "ui/AppContext.h"

// The UI side of NotificationOpener: a notification tells it what to open, and it pushes the
// matching screen. The notification row only calls Notification::open(), never checks kinds.
class ScreenOpener : public NotificationOpener {
public:
    explicit ScreenOpener(AppContext& ctx) : ctx_(ctx) {}
    void openPost(int postId) override;
    void openProfile(int accountId) override;
    void openChat(int accountId) override;

private:
    AppContext& ctx_;
};
