#pragma once
#include <string>

#include "models/Notification.h"

using namespace std;
// "X liked your post" (I1). Repeated likes from one person are stored once.
class LikeNotification : public Notification {
public:
    LikeNotification() = default;
    LikeNotification(int recipientId, int actorId, int postId);

    string text(const string& actorName) const override;
    string tag() const override;
    void open(NotificationOpener& opener) const override;
    int postId() const override { return postId_; }
    bool sameAs(const Notification& other) const override;
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int postId_ = 0;
};
