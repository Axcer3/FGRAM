#include "services/NotificationManager.h"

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

using namespace std;

void NotificationManager::save() {
    s_.notificationRepo().markChanged();
    s_.saveChanged();
}

void NotificationManager::changed(int userId) {
    save();
    s_.events().publish(Event::signal(EventType::NotificationsChanged, userId));
}

void NotificationManager::onEvent(const Event& e) {
    int to = e.recipientId, by = e.userId, id = e.targetId;
    switch (e.type) {
        case EventType::Liked:
            push(make_unique<LikeNotification>(to, by, id));
            break;
        case EventType::Unliked:
            s_.notificationRepo().removeIf([&](const Notification& n) {
                return n.actorId() == by && n.postId() == id && n.tag() == "LIKE";
            });
            changed(0);
            break;
        case EventType::Commented:
            push(make_unique<CommentNotification>(to, by, id, e.detail, e.flag));
            break;
        case EventType::Followed:
            push(make_unique<FollowNotification>(to, by, e.flag));
            break;
        case EventType::FollowAccepted:
            push(make_unique<FollowAcceptedNotification>(to, by));
            break;
        case EventType::Mentioned:
            push(make_unique<MentionNotification>(to, by, id));
            break;
        case EventType::Messaged:
            push(make_unique<MessageNotification>(to, by, e.flag));
            break;
        case EventType::Shared:
            push(make_unique<ShareNotification>(to, by, id));
            break;
        case EventType::StoryReplied:
            push(make_unique<StoryReplyNotification>(to, by, id));
            break;
        case EventType::NoticePublished: {
            vector<int> everyone;
            for (const auto& a : s_.accounts().items()) {
                if (!a->isBot()) {
                    everyone.push_back(a->id());
                }
            }
            for (int r : everyone) {
                push(make_unique<NoticeNotification>(r, by, id, e.detail));
            }
            break;
        }
        default:
            break;
    }
}

void NotificationManager::push(unique_ptr<Notification> n) {
    if (!n) return;
    if (n->recipientId() == n->actorId()) return;
    Account* recipient = s_.users().byId(n->recipientId());
    if (!recipient || recipient->isBot()) return;
    if (!s_.users().visibleTo(n->actorId(), n->recipientId())) return;
    for (const auto& e : s_.notificationRepo().items()) {
        if (n->sameAs(*e)) return;
    }
    int to = n->recipientId();
    s_.notificationRepo().add(move(n));
    changed(to);
}

vector<Notification*> NotificationManager::forUser(int userId) const {
    vector<Notification*> out;
    for (const auto& n : s_.notificationRepo().items()) {
        if (n->recipientId() == userId && s_.users().visibleTo(n->actorId(), userId)) {
            out.push_back(n.get());
        }
    }
    // bubble sort: newest first, tie-break by id descending
    for (size_t i = 0; i < out.size(); ++i) {
        for (size_t j = i + 1; j < out.size(); ++j) {
            if (out[j]->createdAt() > out[i]->createdAt() ||
                (out[j]->createdAt() == out[i]->createdAt() && out[j]->id() > out[i]->id())) {
                swap(out[i], out[j]);
            }
        }
    }
    return out;
}

int NotificationManager::unreadCount(int userId) const {
    int n = 0;
    for (Notification* x : forUser(userId)) {
        if (!x->read()) ++n;
    }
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
    for (const auto& n : s_.notificationRepo().items()) {
        if (n->recipientId() == userId) {
            n->markRead();
        }
    }
    s_.events().activity(userId, "marked all notifications as read");
    changed(userId);
}

void NotificationManager::clear(int userId) {
    s_.notificationRepo().removeIf([&](const Notification& n) { return n.recipientId() == userId; });
    s_.events().activity(userId, "cleared the notification list");
    changed(userId);
}

void NotificationManager::addDigest(int userId, const string& summary) {
    if (!s_.users().byId(userId)) return;
    s_.notificationRepo().add(make_unique<DigestNotification>(userId, summary));
    changed(userId);
}

string NotificationManager::describe(const Notification& n) const {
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