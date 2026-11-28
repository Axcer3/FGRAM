#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include "ui/MenuItem.h"

class Screen;

enum class ToastKind { Info, Success, Error };

// What screens and widgets may ask of the application shell. ScreenManager
// implements it; widgets only know this interface, never the manager itself.
// Every request is deferred to the end of the frame, so a button callback can
// safely pop its own screen.
class Navigator {
public:
    virtual ~Navigator() = default;

    virtual void push(std::unique_ptr<Screen> screen) = 0;
    virtual void pop() = 0;
    virtual void back() = 0;                        // like the back arrow: the screen may handle it first
    virtual void setRoot(std::unique_ptr<Screen> screen) = 0;
    virtual void switchTab(int index) = 0;
    virtual void refreshAll() = 0;                  // every screen rebuilds its lists next frame

    virtual void toast(const std::string& message, ToastKind kind = ToastKind::Info) = 0;
    // A toast with one button, e.g. "Post deleted  [Undo]" (I7, M4).
    virtual void toastAction(const std::string& message, const std::string& actionLabel, std::function<void()> action,
                             float seconds) = 0;
    virtual void confirm(const std::string& title, const std::string& message, const std::string& confirmLabel,
                         bool danger, std::function<void()> onConfirm) = 0;
    virtual void menu(const std::string& title, std::vector<MenuItem> items) = 0;
    virtual void prompt(const std::string& title, const std::string& placeholder, const std::string& initial,
                        bool password, std::function<void(const std::string&)> onSubmit) = 0;
};
