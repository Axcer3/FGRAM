#include "models/Chat.h"

#include <algorithm>
#include <sstream>

#include "core/TypeTag.h"
#include "models/MessageFactory.h"

Chat::Chat(int personA, int personB) : a_(personA), b_(personB) {}

Chat::Chat(const Chat& other) : Entity(other), a_(other.a_), b_(other.b_) {
    for (const auto& m : other.messages_) messages_.push_back(m->clone());
}

Chat& Chat::operator=(const Chat& other) {
    if (this == &other) return *this;
    Chat copy(other);   // copy, then swap: the old messages are released by copy's destructor
    std::swap(a_, copy.a_);
    std::swap(b_, copy.b_);
    std::swap(messages_, copy.messages_);
    setId(other.id());
    return *this;
}

int Chat::typeTag() const { return TypeTag::Chat; }

bool Chat::between(int a, int b) const { return (a_ == a && b_ == b) || (a_ == b && b_ == a); }

Message* Chat::add(std::unique_ptr<Message> m) {
    if (!m) return nullptr;
    if (m->id() == 0) m->setId(Message::takeId());
    else Message::noteId(m->id());
    int id = m->id();
    messages_.push_back(std::move(m));
    std::stable_sort(messages_.begin(), messages_.end(), [](const auto& x, const auto& y) {
        return x->sentAt() != y->sentAt() ? x->sentAt() < y->sentAt() : x->id() < y->id();
    });
    return find(id);
}

std::unique_ptr<Message> Chat::take(int messageId) {
    for (auto it = messages_.begin(); it != messages_.end(); ++it)
        if ((*it)->id() == messageId) {
            std::unique_ptr<Message> out = std::move(*it);
            messages_.erase(it);
            return out;
        }
    return nullptr;
}

Message* Chat::find(int messageId) const {
    for (const auto& m : messages_)
        if (m->id() == messageId) return m.get();
    return nullptr;
}

std::vector<Message*> Chat::messages() const {
    std::vector<Message*> out;
    for (const auto& m : messages_) out.push_back(m.get());
    return out;
}

int Chat::removeIf(const std::function<bool(const Message&)>& pred) {
    auto before = messages_.size();
    messages_.erase(std::remove_if(messages_.begin(), messages_.end(), [&](const auto& m) { return pred(*m); }),
                    messages_.end());
    return static_cast<int>(before - messages_.size());
}

const Message* Chat::last() const { return messages_.empty() ? nullptr : messages_.back().get(); }

Time Chat::lastTime() const { return messages_.empty() ? Time() : messages_.back()->sentAt(); }

int Chat::unreadFor(int userId) const {
    int n = 0;
    for (const auto& m : messages_)
        if (m->receiverId() == userId && m->status() != MessageStatus::Seen) ++n;
    return n;
}

std::string Chat::summaryLine(int viewerId) const {
    const Message* m = last();
    if (!m) return "";
    return (m->senderId() == viewerId ? "You: " : "") + m->summary();
}

bool Chat::markSeenBy(int viewerId) {
    bool changed = false;
    for (const auto& m : messages_)
        if (m->receiverId() == viewerId && m->status() != MessageStatus::Seen) {
            m->markSeen();
            changed = true;
        }
    return changed;
}

bool Chat::sentBy(int accountId) const {
    for (const auto& m : messages_)
        if (m->senderId() == accountId) return true;
    return false;
}

// Each message is written as its type tag, its Id and its own fields packed in a length-prefixed
// block, so an unknown kind can be skipped and the rest of the chat still loads.
void Chat::write(BinaryWriter& out) const {
    out.writeInt(a_).writeInt(b_).writeInt(static_cast<int>(messages_.size()));
    for (const auto& m : messages_) {
        std::ostringstream ps(std::ios::binary);
        BinaryWriter pw(ps);
        pw.writeInt(m->id());
        m->write(pw);
        out.writeInt(m->typeTag()).writeString(ps.str());
    }
}

void Chat::read(BinaryReader& in) {
    a_ = in.readInt();
    b_ = in.readInt();
    int count = in.readInt();
    messages_.clear();
    for (int i = 0; i < count && in.good(); ++i) {
        int tag = in.readInt();
        std::string payload = in.readString();
        std::unique_ptr<Message> m = MessageFactory::make(tag);
        if (!m) continue;
        std::istringstream ps(payload, std::ios::binary);
        BinaryReader pr(ps);
        int id = pr.readInt();
        m->setId(id);
        m->read(pr);
        if (!pr.good()) continue;
        Message::noteId(id);
        messages_.push_back(std::move(m));
    }
}
