#pragma once

// What a notification may ask for when it is clicked. The UI implements it (it knows the
// screens); the model only says which kind of thing it refers to, so each notification acts
// on its own click and the list never checks which kind it holds (N1).
class NotificationOpener {
public:
    virtual ~NotificationOpener() = default;
    virtual void openPost(int postId) = 0;
    virtual void openProfile(int accountId) = 0;
    virtual void openChat(int accountId) = 0;
};
