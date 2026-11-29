#include "models/DigestNotification.h"

#include "core/TypeTag.h"
using namespace std;
// The digest is "from" the recipient's own account, so it is never filtered as a block.
DigestNotification::DigestNotification(int recipientId, const string& summary)
    : Notification(recipientId, recipientId), summary_(summary) {}

int DigestNotification::typeTag() const { return TypeTag::DigestNotification; }

string DigestNotification::text(const string&) const { return "While you were away: " + summary_ + "."; }

void DigestNotification::open(NotificationOpener& opener) const { opener.openProfile(recipientId()); }

void DigestNotification::writeExtra(BinaryWriter& out) const { out.writeString(summary_); }

void DigestNotification::readExtra(BinaryReader& in) { summary_ = in.readString(); }
