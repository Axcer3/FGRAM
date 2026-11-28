#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Listener.h"
#include "models/Notification.h"
#include "services/AccountDataOwner.h"

class Services;

// N1, N2: the notification list. It is a listener: interaction announces events on the bus
// (a like, a comment, a follow, a share, a story reply, a notice ...) and this manager turns
// each one into the right kind of notification - interaction never calls it directly.
// The unread count and the list change together, only through the methods below, and every
// change is announced (NotificationsChanged) so the bell's badge hears about it (F6).
class NotificationManager : public Listener, public AccountDataOwner {
public:
    explicit NotificationManager(Services& s) : s_(s) {}

    void onEvent(const Event& e) override;

    std::vector<Notification*> forUser(int userId) const;   // newest first
    int unreadCount(int userId) const;
    void markRead(int notificationId);
    void markAllRead(int userId);
    void clear(int userId);                                  // empties the list
    void addDigest(int userId, const std::string& summary);  // X9: sent by DigestListener
    std::string describe(const Notification& n) const;      // full sentence with the actor's name

    void removeForPost(int postId);
    void removeRequestFrom(int recipientId, int actorId);   // follow-request notice after accept/decline
    void removeBetween(int a, int b);                       // used when blocking
    void removeAllFor(int userId) override;
    void save();

private:
    // Stores the notification unless it is pointless: to yourself, to a missing account,
    // across a block, or an unread duplicate.
    void push(std::unique_ptr<Notification> n);
    void changed(int userId);   // saves and announces the new unread count
    Services& s_;
};
