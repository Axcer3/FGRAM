#pragma once
#include <string>

#include "models/Notification.h"

using namespace std;
// X9: one summary sent when quiet hours end ("While you were away: 3 likes, 1 comment").
class DigestNotification : public Notification {
public:
    DigestNotification() = default;
    DigestNotification(int recipientId, const string& summary);

    string text(const string& actorName) const override;
    string tag() const override { return "DIGEST"; }
    void open(NotificationOpener& opener) const override;
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    string summary_;
};
