#include "services/ReactAction.h"

#include "services/Services.h"

Result ReactAction::run(Services& s) {
    Chat* chat = s.messages().chatOfMessage(messageId_);
    Message* m = chat ? chat->find(messageId_) : nullptr;
    if (!m || !chat->includes(actorId())) return Result::failure("Message not found.");
    previous_ = m->reaction();
    m->react(reaction_);
    s.messages().save();
    return Result::success(reaction_.empty() ? "Reaction removed." : "Reacted " + reaction_);
}

Result ReactAction::undo(Services& s) {
    Chat* chat = s.messages().chatOfMessage(messageId_);
    Message* m = chat ? chat->find(messageId_) : nullptr;
    if (!m) return Result::failure("Message not found.");
    m->react(previous_);
    s.messages().save();
    return Result::success("Reaction undone.");
}
