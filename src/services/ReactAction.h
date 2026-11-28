#pragma once
#include <string>

#include "services/UndoableAction.h"

// M4: reacting to a message with a small shape ("" clears it). Undo puts the old reaction back.
class ReactAction : public UndoableAction {
public:
    ReactAction(int messageId, int userId, std::string reaction)
        : UndoableAction(userId), messageId_(messageId), reaction_(std::move(reaction)) {}

    Result run(Services& s) override;
    Result undo(Services& s) override;
    std::string undoLabel() const override { return reaction_.empty() ? "Reaction removed" : "Reacted " + reaction_; }

private:
    int messageId_;
    std::string reaction_;
    std::string previous_;
};
