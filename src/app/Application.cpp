#include "app/Application.h"

#include <algorithm>
#include <filesystem>

#include "core/Session.h"
#include "services/Services.h"
#include "ui/AppContext.h"
#include "ui/Gfx.h"
#include "ui/InputState.h"
#include "ui/ImageCache.h"
#include "ui/ScreenFactory.h"
#include "ui/ReminderListener.h"
#include "ui/ScreenManager.h"
#include "ui/actions/ActionRegistry.h"

namespace fs = std::filesystem;

namespace {
constexpr int kDefaultWidth = 480;
constexpr int kDefaultHeight = 820;
constexpr int kMinWidth = 360;
constexpr int kMinHeight = 640;
constexpr double kTickSeconds = 5.0;
}  // namespace

Application::Application(std::string programDir) : programDir_(std::move(programDir)) {}

std::string Application::findAsset(const std::string& relative) const {
    for (const char* base : {"", "../", "../../"}) {
        fs::path p = fs::path(programDir_) / base / relative;
        std::error_code ec;
        if (fs::exists(p, ec)) return p.lexically_normal().generic_string();
    }
    return "";
}

int Application::run() {
    // The data folder lives beside the program (D1).
    // Imported pictures are copied into resources/images/posts (C2, section 8).
    Services services((fs::path(programDir_) / "data").generic_string(),
                      (fs::path(programDir_) / "resources" / "images" / "posts").generic_string());
    std::vector<std::string> startupReport = services.startup().run();
    services.settings().applyStartupTheme();

    int width = std::max(kMinWidth, services.config().getInt("window.width", kDefaultWidth));
    int height = std::max(kMinHeight, services.config().getInt("window.height", kDefaultHeight));
    Gfx::createWindow(width, height, "FASTagram", kMinWidth, kMinHeight);
    Gfx::setWindowIcon(findAsset("resources/images/app_icon.png"));
    std::string font = findAsset("resources/fonts/FASTagram.ttf");
    if (!font.empty()) Gfx::loadFont(font);

    ScreenManager screens;
    ActionRegistry actions;                 // T3: every shortcut is an action object the menus share
    AppContext ctx{services, screens, "", &actions};
    InputState input;
    ReminderListener reminders(services, screens);   // T5: shows what the usage clock announces
    services.events().subscribe(&reminders);
    screens.setRoot(ScreenFactory::makeLogin(ctx));
    for (const auto& line : startupReport) screens.toast(line, ToastKind::Info);

    double sinceTick = 0;
    while (!Gfx::shouldClose()) {
        float dt = Gfx::dt();
        input.poll();

        // --- desktop shortcuts (T3): the same action objects the settings menu lists ---
        bool loggedIn = Session::instance().loggedIn() && services.users().current() != nullptr;
        actions.handleKeys(input, ctx, loggedIn, screens.modalOpen());

        // --- background work ----------------------------------------------------------
        sinceTick += dt;
        if (sinceTick >= kTickSeconds) {
            sinceTick = 0;
            if (loggedIn) {
                services.tick();
                screens.refreshAll();
            }
        }
        services.messages().deliverDue(Time::now());   // M6: the practice partner answers after a moment
        if (loggedIn) {
            services.usage().add(dt, services.settings().usageLimitMinutes());
        }

        // --- frame ---------------------------------------------------------------------
        Gfx::beginFrame(Theme::instance().surfaceAlt());
        screens.update(input, dt);
        screens.draw();
        Gfx::endFrame();
        input.endFrame();
    }

    // Remember the window size and save everything (T2, D1).
    if (!Gfx::isFullscreen()) {
        services.config().set("window.width", Gfx::width()).set("window.height", Gfx::height());
    }
    services.events().unsubscribe(&reminders);
    services.history().commitAll();   // a delete still waiting for undo becomes final
    services.config().save();
    services.saveAll();
    ImageCache::instance().clear();
    Gfx::closeWindow();
    return 0;
}
