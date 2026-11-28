
#pragma once
#include <functional>
#include <memory>
#include <string>

#include "ui/AppContext.h"
#include "ui/Screen.h"

// The one place that knows every screen class.
// Widgets and screens open each other through these calls.
class ScreenFactory {
public:
    static std::unique_ptr<Screen> makeLogin(AppContext& ctx, bool addingAccount = false);
    static std::unique_ptr<Screen> makeSignUp(AppContext& ctx);
    static std::unique_ptr<Screen> makeMain(AppContext& ctx);

    static void openPost(AppContext& ctx, int postId);
    static void openProfile(AppContext& ctx, int userId);
    static void openChat(AppContext& ctx, int userId);
    static void openChatList(AppContext& ctx);
    static void openTag(AppContext& ctx, const std::string& tag);
    static void openStories(AppContext& ctx, int authorId, int highlightId = 0);   // 0 = active stories
    static void openLink(AppContext& ctx, const std::string& link);
    static void openBoard(AppContext& ctx);
    static void openSettings(AppContext& ctx);
    static void openEditProfile(AppContext& ctx);
    static void openFollowers(AppContext& ctx, int userId);
    static void openFollowing(AppContext& ctx, int userId);
    static void openFollowRequests(AppContext& ctx);
    static void openBlocked(AppContext& ctx);
    static void openSavedPosts(AppContext& ctx);
    static void openArchive(AppContext& ctx);
    static void openDrafts(AppContext& ctx);
    static void openStudyGroups(AppContext& ctx);
    static void openGroup(AppContext& ctx, int groupId);

    // Society navigation
    static void openSociety(AppContext& ctx, int societyId);
    static void openSocieties(AppContext& ctx);

    static void openActivityLog(AppContext& ctx);
    static void openReports(AppContext& ctx);       // I5: Admin only
    static void openLogin(AppContext& ctx, bool addingAccount);
    static void pickPerson(AppContext& ctx, const std::string& title, std::function<void(int)> onPick);
};
