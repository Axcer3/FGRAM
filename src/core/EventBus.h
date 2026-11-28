#pragma once
#include <string>
#include <vector>

#include "core/Event.h"
#include "core/Listener.h"

// Delivers each published event to every subscribed listener, in subscription order.
// The bus does not own its listeners (aggregation); a listener must unsubscribe before it is destroyed.
class EventBus {
public:
    void subscribe(Listener* l);
    void unsubscribe(Listener* l);
    std::size_t listenerCount() const { return listeners_.size(); }

    void publish(const Event& e) const;

    // Shorthands used by the managers.
    void activity(int userId, const std::string& text, int target = 0) const;
    void system(const std::string& source, const std::string& text) const;

private:
    std::vector<Listener*> listeners_;
};
