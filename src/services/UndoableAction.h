#pragma once
#include <string>

#include "core/Result.h"

class Services;

// I7, M4: an action object with a take-back. Deleting a post, unsending a message and reacting
// to one are all UndoableActions: each knows how to do itself, how to undo itself and what to
// finish once the take-back window has closed. ActionHistory runs them and keeps the last one.
class UndoableAction {
public:
    explicit UndoableAction(int actorId) : actorId_(actorId) {}
    virtual ~UndoableAction() = default;

    virtual Result run(Services& s) = 0;
    virtual Result undo(Services& s) = 0;
    virtual void commit(Services&) {}             // called once the action can no longer be undone
    virtual std::string undoLabel() const = 0;    // e.g. "Post deleted"

    int actorId() const { return actorId_; }

private:
    int actorId_;
};
