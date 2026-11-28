#pragma once
#include <map>
#include <string>

#include "core/Listener.h"

class Services;

// X9: the digest piece of calm mode. While a calm-mode account is inside its quiet hours it
// counts the likes, comments, follows and messages that arrive; on the first clock tick after
// the quiet hours end it sends one DigestNotification with the totals. The quiet-hours rule
// itself is QuietHours on the account - this listener only asks it.
class DigestListener : public Listener {
public:
    explicit DigestListener(Services& s) : s_(s) {}
    void onEvent(const Event& e) override;

private:
    void flushFinished();
    std::string summaryOf(const std::map<std::string, int>& counts) const;

    Services& s_;
    std::map<int, std::map<std::string, int>> pending_;   // account -> "like" -> 3
};
