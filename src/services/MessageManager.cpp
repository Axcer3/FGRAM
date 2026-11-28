#include "services/MessageManager.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "models/PhotoMessage.h"
#include "models/ShareMessage.h"
#include "models/StoryReplyMessage.h"
#include "models/TextMessage.h"
#include "services/ReactAction.h"
#include "services/Services.h"
#include "services/UnsendMessageAction.h"

void MessageManager::save() {
    s_.chatRepo().markChanged();   // the file layer writes it now and again on exit
    s_.saveChanged();
}

Result MessageManager::validate(int from, int to) const {
    if (!s_.users().byId(from) || !s_.users().byId(to)) return Result::failure("Account not found.");
    if (from == to) return Result::failure("You cannot message yourself.");
    if (!s_.users().visibleTo(from, to)) return Result::failure("You cannot message this account.");
    return Result::success();
}

Chat* MessageManager::chatBetween(int a, int b) const {
    for (const auto& c : s_.chatRepo().items())
        if (c->between(a, b)) return c.get();
    return nullptr;
}

Chat& MessageManager::chatFor(int a, int b) {
    if (Chat* c = chatBetween(a, b)) return *c;
    return *s_.chatRepo().add(std::make_unique<Chat>(a, b));
}

Chat* MessageManager::chatOfMessage(int messageId) const {
    for (const auto& c : s_.chatRepo().items())
        if (c->find(messageId)) return c.get();
    return nullptr;
}

// Every kind of message arrives here: it is stored in its chat, marked delivered, and the
// interaction is announced so the notification list and the activity log hear about it.
Result MessageManager::deliver(std::unique_ptr<Message> msg, EventType kind, int targetId, const std::string& logText) {
    int from = msg->senderId(), to = msg->receiverId();
    msg->markDelivered();
    Chat& chat = chatFor(from, to);
    Message* stored = chat.add(std::move(msg));
    s_.follows().allowChat(from, to);  // answering a request accepts it
    bool request = isRequest(to, from);   // does it wait in the receiver's requests folder?
    save();

    Account* receiver = s_.users().byId(to);
    std::string reply = receiver->autoReply(stored->summary());   // M6: only the bot answers
    if (!reply.empty()) {
        stored->markSeen();
        pending_.push_back({to, from, reply, Time::now().plusSeconds(kBotDelaySeconds)});
    }
    s_.events().publish(Event::interaction(kind, from, to, targetId, logText, request));
    return Result::success("Sent.");
}

Result MessageManager::sendText(int from, int to, const std::string& text) {
    Result v = validate(from, to);
    if (!v) return v;
    std::string t = TextUtil::trim(text);
    if (t.empty()) return Result::failure("Type a message first.");
    if (t.size() > 500) return Result::failure("Messages are limited to 500 characters.");
    return deliver(std::make_unique<TextMessage>(from, to, t), EventType::Messaged, 0,
                   "sent a message to " + s_.users().handleOf(to));
}

Result MessageManager::sendPhoto(int from, int to, const std::string& image, const std::string& caption) {
    Result v = validate(from, to);
    if (!v) return v;
    if (image.empty()) return Result::failure("Choose a picture first.");
    return deliver(std::make_unique<PhotoMessage>(from, to, image, TextUtil::trim(caption)), EventType::Messaged, 0,
                   "sent a photo to " + s_.users().handleOf(to));
}

Result MessageManager::sendShare(int from, int to, int postId, const std::string& note) {
    Result v = validate(from, to);
    if (!v) return v;
    Post* p = s_.posts().find(postId);
    if (!p || !s_.feed().canView(*p, to) || !s_.feed().canView(*p, from))
        return Result::failure("This post cannot be shared with that person.");
    return deliver(std::make_unique<ShareMessage>(from, to, postId, TextUtil::trim(note)), EventType::Shared, postId,
                   "shared post #" + std::to_string(postId) + " with " + s_.users().handleOf(to));
}

Result MessageManager::sendStoryReply(int from, int storyId, const std::string& text) {
    Story* st = s_.stories().find(storyId);
    if (!st) return Result::failure("This story is gone.");
    Result v = validate(from, st->authorId());
    if (!v) return v;
    std::string t = TextUtil::trim(text);
    if (t.empty()) return Result::failure("Write a reply first.");
    return deliver(std::make_unique<StoryReplyMessage>(from, st->authorId(), storyId, st->image(), TextUtil::truncate(t, 200)),
                   EventType::StoryReplied, storyId, "replied to story #" + std::to_string(storyId));
}

void MessageManager::deliverDue(const Time& now) {
    std::vector<PendingReply> due;
    for (auto it = pending_.begin(); it != pending_.end();) {
        if (it->due <= now) {
            due.push_back(*it);
            it = pending_.erase(it);
        } else {
            ++it;
        }
    }
    for (const auto& r : due) {
        if (!s_.users().byId(r.from) || !s_.users().byId(r.to)) continue;
        auto msg = std::make_unique<TextMessage>(r.from, r.to, r.text);
        msg->markDelivered();
        chatFor(r.from, r.to).add(std::move(msg));
        save();
        s_.events().publish(Event::interaction(EventType::Messaged, r.from, r.to, 0, "practice partner replied"));
    }
}

std::vector<Message*> MessageManager::thread(int a, int b) const {
    Chat* c = chatBetween(a, b);
    return c ? c->messages() : std::vector<Message*>{};
}

// M5: messages from people you do not follow wait in a separate list. The same rules decide
// as everywhere else: the follow graph and restrict.
bool MessageManager::isRequest(int viewer, int other) const {
    Account* o = s_.users().byId(other);
    if (!o || o->isBot()) return false;
    Chat* c = chatBetween(viewer, other);
    if (!c || !c->sentBy(other)) return false;
    if (s_.follows().isRestricted(viewer, other)) return true;   // restricted people always land in requests
    if (c->sentBy(viewer) || s_.follows().isFollowing(viewer, other) || s_.follows().chatAllowed(viewer, other)) return false;
    return true;
}

std::vector<Chat*> MessageManager::chats(int userId, bool requests) const {
    std::vector<Chat*> out;
    for (const auto& c : s_.chatRepo().items()) {
        if (!c->includes(userId) || c->empty()) continue;
        int other = c->other(userId);
        if (!s_.users().visibleTo(userId, other)) continue;   // blocked people vanish from chats too
        if (isRequest(userId, other) == requests) out.push_back(c.get());
    }
    std::sort(out.begin(), out.end(), [](const Chat* a, const Chat* b) { return a->lastTime() > b->lastTime(); });
    return out;
}

int MessageManager::unreadCount(int userId) const {
    int n = 0;
    for (Chat* c : chats(userId, false)) n += c->unreadFor(userId);
    return n;
}

int MessageManager::requestCount(int userId) const { return static_cast<int>(chats(userId, true).size()); }

void MessageManager::markSeen(int viewer, int other) {
    Chat* c = chatBetween(viewer, other);
    if (c && c->markSeenBy(viewer)) save();
    for (auto* n : s_.notifications().forUser(viewer))
        if (n->actorId() == other && n->tag() == "MESSAGE" && !n->read()) s_.notifications().markRead(n->id());
}

Result MessageManager::react(int messageId, int userId, const std::string& reaction) {
    return s_.history().perform(std::make_unique<ReactAction>(messageId, userId, reaction));
}

Result MessageManager::unsend(int messageId, int userId) {
    return s_.history().perform(std::make_unique<UnsendMessageAction>(messageId, userId));
}

Result MessageManager::acceptRequest(int viewer, int other) {
    if (!isRequest(viewer, other)) return Result::failure("No request to accept.");
    s_.follows().setRestricted(viewer, other, false);
    s_.follows().allowChat(viewer, other);
    return Result::success("Request accepted.");
}

Result MessageManager::declineRequest(int viewer, int other) {
    s_.chatRepo().removeIf([&](const Chat& c) { return c.between(viewer, other); });
    save();
    return Result::success("Request deleted.");
}

void MessageManager::removeSharesOf(int postId) {
    int removed = 0;
    for (const auto& c : s_.chatRepo().items())
        removed += c->removeIf([&](const Message& m) { return m.sharedPostId() == postId; });
    if (removed > 0) save();
}

// The chats this account is part of go with it (the chat owns its messages).
void MessageManager::removeAllFor(int userId) {
    pending_.erase(std::remove_if(pending_.begin(), pending_.end(),
                                  [&](const PendingReply& r) { return r.from == userId || r.to == userId; }),
                   pending_.end());
    s_.chatRepo().removeIf([&](const Chat& c) { return c.includes(userId); });
    save();
}
