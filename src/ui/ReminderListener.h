#pragma once
#include "core/Listener.h"
#include "ui/Navigator.h"

class Services;

// T5: the usage clock announces itself on the event bus; this listener is who shows it.
// X9: during calm-mode quiet hours the reminder stays silent.
class ReminderListener : public Listener {
public:
    ReminderListener(Services& s, Navigator& nav) : s_(s), nav_(nav) {}
    void onEvent(const Event& e) override;

private:
    Services& s_;
    Navigator& nav_;
};
