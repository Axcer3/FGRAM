#include "services/BackupService.h"

#include <algorithm>
#include <ctime>
#include <string>
#include <vector>

#include "services/Services.h"

namespace {
const std::vector<std::string> kFiles = {
    "users.dat",  "posts.dat",       "comments.dat", "messages.dat", "follows.dat",  "stories.dat",
    "notifications.dat", "groups.dat", "config.txt", "users_index.txt", "tags.txt", "activity.log",
    "reports.txt"};

std::string stamp() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[32];
    std::strftime(buf, sizeof buf, "%Y%m%d-%H%M%S", &tm);
    return buf;
}

}  // namespace

// Every file operation goes through FileManager, the one class that owns the data folder:
// no screen ever touches the files directly (D4).
Result BackupService::backup() {
    s_.saveAll();
    FileManager& files = s_.files();
    std::string name = stamp();
    std::string dst = s_.backupsDir() + "/" + name;
    if (!files.copyFiles(s_.dataDir(), dst, kFiles) || !files.copyFiles(s_.imagesDir(), dst + "/images", s_.images().storedNames()))
        return Result::failure("Backup failed - could not write files.");
    s_.events().activity(s_.users().currentId(), "created backup " + name);
    return Result::success("Backup saved: " + name);
}

std::vector<std::string> BackupService::list() const { return s_.files().subfolders(s_.backupsDir()); }

Result BackupService::restore(const std::string& name) {
    FileManager& files = s_.files();
    std::string src = s_.backupsDir() + "/" + name;
    std::vector<std::string> backed = files.subfolders(s_.backupsDir());
    if (std::find(backed.begin(), backed.end(), name) == backed.end()) return Result::failure("That backup is missing.");
    if (!files.copyFiles(src, s_.dataDir(), kFiles)) return Result::failure("That backup is incomplete.");
    files.copyFiles(src + "/images", s_.imagesDir(), files.fileNames(src + "/images"));
    s_.loadAll();
    s_.index().rebuildUsers(s_.accounts());
    s_.index().rebuildTags(s_.postRepo(), Time::now());
    s_.events().system("system", "restored backup " + name);
    return Result::success("Restored backup " + name);
}
