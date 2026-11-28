#include "core/Event.h"

Event Event::activity(int user, const std::string& text, int target) {
    return Event{EventType::Activity, user, target, "", text, 0, false, ""};
}

Event Event::system(const std::string& source, const std::string& text) {
    return Event{EventType::System, 0, 0, source, text, 0, false, ""};
}

Event Event::moderation(int adminId, const std::string& text, int target) {
    return Event{EventType::Moderation, adminId, target, "", text, 0, false, ""};
}

Event Event::lostFoundClaimed(int user, int postId) {
    return Event{EventType::LostFoundClaimed, user, postId, "",
                 "marked lost & found post #" + std::to_string(postId) + " as claimed", 0, false, ""};
}

Event Event::groupRole(int user, int groupId, const std::string& text) {
    return Event{EventType::GroupRoleChanged, user, groupId, "", text, 0, false, ""};
}

Event Event::interaction(EventType type, int actor, int recipient, int target, const std::string& text, bool flag,
                         const std::string& detail) {
    return Event{type, actor, target, "", text, recipient, flag, detail};
}

Event Event::signal(EventType type, int recipient, int target) {
    return Event{type, 0, target, "", "", recipient, false, ""};
}

bool Event::isInteraction() const {
    return type >= EventType::Liked && type <= EventType::NoticePublished;
}

bool Event::isSignal() const {
    return type >= EventType::NotificationsChanged;
}
