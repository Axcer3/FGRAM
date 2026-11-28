#pragma once
#include <string>

#include "models/Notification.h"

// "X sent you a message" or a message request (M1, M5).
class MessageNotification : public Notification {
public:
    MessageNotification() = default;
    MessageNotification(int recipientId, int actorId, bool request);

    std::string text(const std::string& actorName) const override;
    std::string tag() const override;
    void open(NotificationOpener& opener) const override;
    bool sameAs(const Notification& other) const override;
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    bool request_ = false;
};
