#include "services/Services.h"

#include <filesystem>

#include "core/TextUtil.h"
#include "models/Comment.h"

namespace fs = std::filesystem;

Services::Services(const std::string &dataDir, const std::string &imagesDir)
    : files_(dataDir),
      images_(imagesDir.empty() ? dataDir + "/images" : imagesDir),
      accounts_(dataDir + "/users.dat", &ModelFactory::makeAccount),
      postRepo_(dataDir + "/posts.dat", &ModelFactory::makePost),
      commentRepo_(dataDir + "/comments.dat", &ModelFactory::makeComment),
      chatRepo_(dataDir + "/messages.dat", &ModelFactory::makeChat),
      followRepo_(dataDir + "/follows.dat", &ModelFactory::makeFollow),
      storyRepo_(dataDir + "/stories.dat", &ModelFactory::makeStoryItem),
      notificationRepo_(dataDir + "/notifications.dat", &ModelFactory::makeNotification),
      groupRepo_(dataDir + "/groups.dat", &ModelFactory::makeGroup),
      config_(files_),
      activity_(files_),
      reports_(files_),
      moderation_(files_, "moderation.log"),
      activityListener_(activity_),
      moderationListener_(moderation_),
      index_(files_),
      users_(*this),
      posts_(*this),
      comments_(*this),
      follows_(*this),
      stories_(*this),
      messages_(*this),
      notifications_(*this),
      groups_(*this),
      collections_(*this),
      feed_(*this),
      search_(*this),
      backup_(*this),
      exporter_(*this),
      startup_(*this),
      history_(*this),
      usage_(bus_),
      settings_(*this),
      digest_(*this)
{
    // Order matters: posts first (their comments, likes and pictures go with them), follows last.
    owners_ = {&posts_, &comments_, &stories_, &messages_, &notifications_, &groups_, &follows_};
    bus_.subscribe(&activityListener_);
    bus_.subscribe(&moderationListener_);
    bus_.subscribe(&counter_);
    bus_.subscribe(&notifications_); // notifications listen to interaction events
    bus_.subscribe(&digest_);
}

Services::~Services()
{
    bus_.unsubscribe(&activityListener_);
    bus_.unsubscribe(&moderationListener_);
    bus_.unsubscribe(&counter_);
    bus_.unsubscribe(&notifications_);
    bus_.unsubscribe(&digest_);
}

void Services::loadAll()
{
    history_.commitAll();
    accounts_.load();
    postRepo_.load();
    commentRepo_.load();
    chatRepo_.load();
    followRepo_.load();
    storyRepo_.load();
    notificationRepo_.load();
    groupRepo_.load();
    config_.load();
}

void Services::saveAll()
{
    accounts_.save();
    postRepo_.save();
    commentRepo_.save();
    chatRepo_.save();
    followRepo_.save();
    storyRepo_.save();
    notificationRepo_.save();
    groupRepo_.save();
    saveIds();
    index_.rebuildUsers(accounts_);
    index_.rebuildTags(postRepo_, Time::now());
}

void Services::saveChanged()
{
    bool usersChanged = accounts_.changed(), postsChanged = postRepo_.changed();
    bool any = usersChanged || postsChanged || commentRepo_.changed() || chatRepo_.changed() ||
               followRepo_.changed() || storyRepo_.changed() || notificationRepo_.changed() || groupRepo_.changed();
    if (!any)
        return;
    accounts_.saveIfChanged();
    postRepo_.saveIfChanged();
    commentRepo_.saveIfChanged();
    chatRepo_.saveIfChanged();
    followRepo_.saveIfChanged();
    storyRepo_.saveIfChanged();
    notificationRepo_.saveIfChanged();
    groupRepo_.saveIfChanged();
    saveIds();
    if (usersChanged)
        index_.rebuildUsers(accounts_);
    if (postsChanged)
        index_.rebuildTags(postRepo_, Time::now());
}

void Services::saveIds()
{
    config_.set("next.id.users", Repository<Account>::nextId())
        .set("next.id.posts", Repository<Post>::nextId())
        .set("next.id.comments", Repository<Comment>::nextId())
        .set("next.id.chats", Repository<Chat>::nextId())
        .set("next.id.messages", Message::nextId())
        .set("next.id.follows", Repository<Follow>::nextId())
        .set("next.id.stories", Repository<StoryItem>::nextId())
        .set("next.id.notifications", Repository<Notification>::nextId())
        .set("next.id.groups", Repository<Group>::nextId());
    config_.save();
}

void Services::loadIds()
{
    Repository<Account>::reserveIdsBelow(config_.getInt("next.id.users", 1));
    Repository<Post>::reserveIdsBelow(config_.getInt("next.id.posts", 1));
    Repository<Comment>::reserveIdsBelow(config_.getInt("next.id.comments", 1));
    Repository<Chat>::reserveIdsBelow(config_.getInt("next.id.chats", 1));
    Message::noteId(config_.getInt("next.id.messages", 1) - 1);
    Repository<Follow>::reserveIdsBelow(config_.getInt("next.id.follows", 1));
    Repository<StoryItem>::reserveIdsBelow(config_.getInt("next.id.stories", 1));
    Repository<Notification>::reserveIdsBelow(config_.getInt("next.id.notifications", 1));
    Repository<Group>::reserveIdsBelow(config_.getInt("next.id.groups", 1));
}

// The program clock (P10, S3, X7, I7): visibility changes on the next tick, without a restart.
void Services::tick()
{
    Time now = Time::now();
    posts_.publishDue();
    history_.expire(now);
    stories_.purgeExpired();
    bus_.publish(Event::signal(EventType::ClockTick, 0));
}

bool Services::imageInUse(const std::string &path) const
{
    for (const auto &p : postRepo_.items())
    {
        auto imgs = p->images();

        for (const auto &img : imgs)
        {
            if (img == path)
            {
                return true;
            }
        }
    }

    for (const auto &st : storyRepo_.items())
    {
        if (st->usesImage(path))
        {
            return true;
        }
    }

    for (const auto &c : chatRepo_.items())
    {
        for (Message *m : c->messages())
        {
            if (m->usesImage(path))
            {
                return true;
            }
        }
    }

    return false;
}

void Services::removeUnusedImages(const std::vector<std::string> &paths)
{
    images_.removeUnused(paths, [this](const std::string &p)
                         { return imageInUse(p); });
}
