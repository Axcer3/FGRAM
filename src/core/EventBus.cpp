#include "core/EventBus.h"

#include <algorithm>

void EventBus::subscribe(Listener* l) {
    if (l && std::find(listeners_.begin(), listeners_.end(), l) == listeners_.end()) listeners_.push_back(l);
}

void EventBus::unsubscribe(Listener* l) {
    listeners_.erase(std::remove(listeners_.begin(), listeners_.end(), l), listeners_.end());
}

void EventBus::publish(const Event& e) const {
    auto snapshot = listeners_;  // a listener may (un)subscribe while handling an event
    for (Listener* l : snapshot) l->onEvent(e);
}

void EventBus::activity(int userId, const std::string& text, int target) const {
    publish(Event::activity(userId, text, target));
}

void EventBus::system(const std::string& source, const std::string& text) const {
    publish(Event::system(source, text));
}
