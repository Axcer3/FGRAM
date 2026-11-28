#pragma once
#include <string>
#include <vector>

#include "models/Account.h"
#include "models/Comment.h"
#include "models/Follow.h"
#include "models/Group.h"
#include "models/Chat.h"
#include "models/Message.h"
#include "models/Notification.h"
#include "models/Post.h"
#include "models/Story.h"
#include "models/StoryItem.h"
#include "core/EventBus.h"
#include "services/ActivityLog.h"
#include "services/BackupService.h"
#include "services/ActionHistory.h"
#include "services/CollectionManager.h"
#include "services/CommentManager.h"
#include "services/ConfigFile.h"
#include "services/DigestListener.h"
#include "services/ExportService.h"
#include "services/FileManager.h"
#include "services/ImageStore.h"
#include "services/FeedService.h"
#include "services/FollowManager.h"
#include "services/ActivityLogListener.h"
#include "services/EventCounter.h"
#include "services/ModerationLogListener.h"
#include "services/GroupManager.h"
#include "services/MessageManager.h"
#include "services/ModelFactory.h"
#include "services/NotificationManager.h"
#include "services/PostManager.h"
#include "services/ReportLog.h"
#include "services/Repository.h"
#include "services/SearchEngine.h"
#include "services/SettingsManager.h"
#include "services/StartupChecker.h"
#include "services/StoryManager.h"
#include "services/TextIndex.h"
#include "services/UsageTracker.h"
#include "services/UserManager.h"

// Facade that owns every repository, log and manager (composition). The managers
// hold a reference back to it so they can cooperate, which is how deleting a post
// can also clean up its comments, notifications and saved entries.
class Services {
public:
    // dataDir holds the .dat and .txt files; imagesDir receives imported pictures
    // (resources/images/posts beside the program; "" means dataDir/images, used by the tests).
    explicit Services(const std::string& dataDir, const std::string& imagesDir = "");
    ~Services();

    // --- repositories ----------------------------------------------------------
    Repository<Account>& accounts() { return accounts_; }
    Repository<Post>& postRepo() { return postRepo_; }
    Repository<Comment>& commentRepo() { return commentRepo_; }
    Repository<Chat>& chatRepo() { return chatRepo_; }          // messages.dat: chats and their messages
    Repository<Follow>& followRepo() { return followRepo_; }
    Repository<StoryItem>& storyRepo() { return storyRepo_; }   // stories.dat: stories and highlights
    Repository<Notification>& notificationRepo() { return notificationRepo_; }
    Repository<Group>& groupRepo() { return groupRepo_; }

    // --- files -------------------------------------------------------------------
    FileManager& files() { return files_; }
    ImageStore& images() { return images_; }
    ConfigFile& config() { return config_; }
    ActivityLog& activity() { return activity_; }
    EventBus& events() { return bus_; }
    EventCounter& eventCounter() { return counter_; }
    ReportLog& reports() { return reports_; }
    TextIndex& index() { return index_; }

    // --- managers --------------------------------------------------------------
    UserManager& users() { return users_; }
    PostManager& posts() { return posts_; }
    CommentManager& comments() { return comments_; }
    FollowManager& follows() { return follows_; }
    StoryManager& stories() { return stories_; }
    MessageManager& messages() { return messages_; }
    NotificationManager& notifications() { return notifications_; }
    GroupManager& groups() { return groups_; }
    CollectionManager& collections() { return collections_; }
    FeedService& feed() { return feed_; }
    SearchEngine& search() { return search_; }
    BackupService& backup() { return backup_; }
    ExportService& exporter() { return exporter_; }
    StartupChecker& startup() { return startup_; }
    ActionHistory& history() { return history_; }
    UsageTracker& usage() { return usage_; }
    SettingsManager& settings() { return settings_; }

    // The ownership map: every manager that keeps records an account owns (A6).
    const std::vector<AccountDataOwner*>& accountDataOwners() const { return owners_; }

    // --- files and housekeeping --------------------------------------------------
    const std::string& dataDir() const { return files_.dataDir(); }
    std::string path(const std::string& file) const { return files_.path(file); }
    std::string imagesDir() const { return images_.folder(); }
    std::string backupsDir() const { return files_.path("backups"); }

    void loadAll();       // reloads every binary file (used after a restore)
    void saveAll();       // writes every file (on exit and after big changes)
    void saveChanged();   // writes only the files whose records were marked changed (D1)
    void saveIds();       // the next free Id of each record kind -> config.txt
    void loadIds();       // config.txt -> Id counters (never lower than what the files hold)
    void tick();          // the program clock: scheduled posts, story expiry, undo expiry, capsules

    // Copies a picture the person chose into the image store; returns its stored name or "".
    std::string importImage(const std::string& sourcePath) { return images_.importFile(sourcePath); }
    // Deletes copied pictures that no remaining post, story or message uses.
    void removeUnusedImages(const std::vector<std::string>& paths);
    bool imageInUse(const std::string& path) const;

private:
    FileManager files_;                  // first: everything below reads and writes through it
    ImageStore images_;
    Repository<Account> accounts_;
    Repository<Post> postRepo_;
    Repository<Comment> commentRepo_;
    Repository<Chat> chatRepo_;
    Repository<Follow> followRepo_;
    Repository<StoryItem> storyRepo_;
    Repository<Notification> notificationRepo_;
    Repository<Group> groupRepo_;
    ConfigFile config_;
    ActivityLog activity_;
    ReportLog reports_;
    TextLog moderation_;
    EventBus bus_;                       // before the managers: they publish to it
    ActivityLogListener activityListener_;
    ModerationLogListener moderationListener_;
    EventCounter counter_;
    TextIndex index_;
    UserManager users_;
    PostManager posts_;
    CommentManager comments_;
    FollowManager follows_;
    StoryManager stories_;
    MessageManager messages_;
    NotificationManager notifications_;
    GroupManager groups_;
    CollectionManager collections_;
    FeedService feed_;
    SearchEngine search_;
    BackupService backup_;
    ExportService exporter_;
    StartupChecker startup_;
    ActionHistory history_;
    UsageTracker usage_;
    std::vector<AccountDataOwner*> owners_;
    SettingsManager settings_;
    DigestListener digest_;              // X9: calm-mode digest
};
