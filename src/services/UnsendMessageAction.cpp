#include "services/UnsendMessageAction.h"

#include "services/Services.h"

Result UnsendMessageAction::run(Services& s) {
    Chat* chat = s.messages().chatOfMessage(messageId_);
    Message* m = chat ? chat->find(messageId_) : nullptr;
    if (!m || m->senderId() != actorId()) return Result::failure("You can only unsend your own messages.");
    chatId_ = chat->id();
    message_ = chat->take(messageId_);
    s.events().activity(actorId(), "unsent a message");
    s.messages().save();
    return Result::success("Message unsent.");
}

Result UnsendMessageAction::undo(Services& s) {
    Chat* chat = s.chatRepo().find(chatId_);
    if (!chat || !message_) return Result::failure("That chat is gone.");
    chat->add(std::move(message_));
    s.messages().save();
    return Result::success("Message restored.");
}

void UnsendMessageAction::commit(Services& s) {
    if (!message_) return;
    std::vector<std::string> images;
    for (const auto& path : s.images().storedFiles())
        if (message_->usesImage(path)) images.push_back(path);
    message_.reset();
    s.removeUnusedImages(images);
}
