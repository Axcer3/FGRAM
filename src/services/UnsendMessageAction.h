#pragma once
#include <memory>

#include "models/Message.h"
#include "services/UndoableAction.h"

// M4: removing your own message. The same kind of action object as the undo of I7: the
// message is kept until the take-back window closes.
class UnsendMessageAction : public UndoableAction {
public:
    UnsendMessageAction(int messageId, int userId) : UndoableAction(userId), messageId_(messageId) {}

    Result run(Services& s) override;
    Result undo(Services& s) override;
    void commit(Services& s) override;
    std::string undoLabel() const override { return "Message unsent"; }

private:
    int messageId_;
    int chatId_ = 0;
    std::unique_ptr<Message> message_;
};
