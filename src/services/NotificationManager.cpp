#include "services/NotificationManager.h"

#include <algorithm>

#include "models/CommentNotification.h"
#include "models/DigestNotification.h"
#include "models/FollowAcceptedNotification.h"
#include "models/FollowNotification.h"
#include "models/LikeNotification.h"
#include "models/MentionNotification.h"
#include "models/MessageNotification.h"
#include "models/NoticeNotification.h"
#include "models/ShareNotification.h"
#include "models/StoryReplyNotification.h"
#include "services/Services.h"

void NotificationManager::save() {
    s_.notificationRepo().markChanged();   // the file layer writes it now and again on exit
    s_.saveChanged();
}

void NotificationManager::changed(int userId) {
    save();
    s_.events().publish(Event::signal(EventType::NotificationsChanged, userId));
}

// The one place that decides which kind of notification an event becomes.
void NotificationManager::onEvent(const Event& e) {
    int to = e.recipientId, by = e.userId, id = e.targetId;
    switch (e.type) {
        case EventType::Liked: push(std::make_unique<LikeNotification>(to, by, id)); break;
        case EventType::Unliked:
            s_.notificationRepo().removeIf([&](const Notification& n) {
                return n.actorId() == by && n.postId() == id && n.tag() == "LIKE";
            });
            changed(0);
            break;
        case EventType::Commented: push(std::make_unique<CommentNotification>(to, by, id, e.detail, e.flag)); break;
        case EventType::Followed: push(std::make_unique<FollowNotification>(to, by, e.flag)); break;
        case EventType::FollowAccepted: push(std::make_unique<FollowAcceptedNotification>(to, by)); break;
        case EventType::Mentioned: push(std::make_unique<MentionNotification>(to, by, id)); break;
        case EventType::Messaged: push(std::make_unique<MessageNotification>(to, by, e.flag)); break;
        case EventType::Shared: push(std::make_unique<ShareNotification>(to, by, id)); break;
        case EventType::StoryReplied: push(std::make_unique<StoryReplyNotification>(to, by, id)); break;
        case EventType::NoticePublished: {   // one notification for every account (X2)
            std::vector<int> everyone;
            for (const auto& a : s_.accounts().items())
                if (!a->isBot()) everyone.push_back(a->id());
            for (int r : everyone) push(std::make_unique<NoticeNotification>(r, by, id, e.detail));
            break;
        }
        default: break;
    }
}

void NotificationManager::push(std::unique_ptr<Notification> n) {
    if (!n) return;
    if (n->recipientId() == n->actorId()) return;   // nobody is notified about themselves
    Account* recipient = s_.users().byId(n->recipientId());
    if (!recipient || recipient->isBot()) return;
    if (!s_.users().visibleTo(n->actorId(), n->recipientId())) return;   // blocked people never reach each other
    for (const auto& e : s_.notificationRepo().items())
        if (n->sameAs(*e)) return;
    int to = n->recipientId();
    s_.notificationRepo().add(std::move(n));
    changed(to);
}

std::vector<Notification*> NotificationManager::forUser(int userId) const {
    std::vector<Notification*> out;
    for (const auto& n : s_.notificationRepo().items())
        if (n->recipientId() == userId && s_.users().visibleTo(n->actorId(), userId)) out.push_back(n.get());
    std::sort(out.begin(), out.end(), [](const Notification* a, const Notification* b) {
        return a->createdAt() != b->createdAt() ? a->createdAt() > b->createdAt() : a->id() > b->id();
    });
    return out;
}

int NotificationManager::unreadCount(int userId) const {
    int n = 0;
    for (Notification* x : forUser(userId))
        if (!x->read()) ++n;
    return n;
}

void NotificationManager::markRead(int notificationId) {
    if (Notification* n = s_.notificationRepo().find(notificationId)) {
        if (n->read()) return;
        n->markRead();
        changed(n->recipientId());
    }
}

void NotificationManager::markAllRead(int userId) {
    for (const auto& n : s_.notificationRepo().items())
        if (n->recipientId() == userId) n->markRead();
    s_.events().activity(userId, "marked all notifications as read");
    changed(userId);
}

void NotificationManager::clear(int userId) {
    s_.notificationRepo().removeIf([&](const Notification& n) { return n.recipientId() == userId; });
    s_.events().activity(userId, "cleared the notification list");
    changed(userId);
}

void NotificationManager::addDigest(int userId, const std::string& summary) {
    if (!s_.users().byId(userId)) return;
    s_.notificationRepo().add(std::make_unique<DigestNotification>(userId, summary));
    changed(userId);
}

std::string NotificationManager::describe(const Notification& n) const {
    return n.text(s_.users().nameOf(n.actorId()));
}

void NotificationManager::removeForPost(int postId) {
    s_.notificationRepo().removeIf([&](const Notification& n) { return n.postId() == postId; });
    changed(0);
}

void NotificationManager::removeRequestFrom(int recipientId, int actorId) {
    s_.notificationRepo().removeIf([&](const Notification& n) {
        return n.recipientId() == recipientId && n.actorId() == actorId && n.isFollowRequest();
    });
    changed(recipientId);
}

void NotificationManager::removeBetween(int a, int b) {
    s_.notificationRepo().removeIf([&](const Notification& n) {
        return (n.recipientId() == a && n.actorId() == b) || (n.recipientId() == b && n.actorId() == a);
    });
    changed(a);
}

void NotificationManager::removeAllFor(int userId) {
    s_.notificationRepo().removeIf(
        [&](const Notification& n) { return n.recipientId() == userId || n.actorId() == userId; });
    changed(0);
}
