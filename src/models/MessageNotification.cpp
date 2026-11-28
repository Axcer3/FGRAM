#include "models/MessageNotification.h"

#include "core/TypeTag.h"

MessageNotification::MessageNotification(int recipientId, int actorId, bool request)
    : Notification(recipientId, actorId), request_(request) {}

int MessageNotification::typeTag() const { return TypeTag::MessageNotification; }

std::string MessageNotification::text(const std::string& actorName) const { return actorName + (request_ ? " sent you a message request." : " sent you a message."); }

std::string MessageNotification::tag() const { return "MESSAGE"; }

void MessageNotification::open(NotificationOpener& opener) const { opener.openChat(actorId()); }

bool MessageNotification::sameAs(const Notification& other) const {
    return !other.read() && other.tag() == tag() && other.actorId() == actorId() && other.recipientId() == recipientId();
}

void MessageNotification::writeExtra(BinaryWriter& out) const { out.writeBool(request_); }

void MessageNotification::readExtra(BinaryReader& in) {
    request_ = in.readBool();
}
