#pragma once
#include <string>

#include "models/Notification.h"

// X9: one summary sent when quiet hours end ("While you were away: 3 likes, 1 comment").
class DigestNotification : public Notification {
public:
    DigestNotification() = default;
    DigestNotification(int recipientId, const std::string& summary);

    std::string text(const std::string& actorName) const override;
    std::string tag() const override { return "DIGEST"; }
    void open(NotificationOpener& opener) const override;
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string summary_;
};
