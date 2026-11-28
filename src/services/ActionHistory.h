#pragma once
#include <memory>
#include <string>

#include "core/Result.h"
#include "core/Time.h"
#include "services/UndoableAction.h"

class Services;

// Runs UndoableActions and keeps the latest one for a few seconds so it can be taken back
// (I7: "a deleted post stays recoverable for five seconds"). The program clock calls expire().
class ActionHistory {
public:
    static constexpr int kWindowSeconds = 5;

    explicit ActionHistory(Services& s) : s_(s) {}
    ~ActionHistory();

    Result perform(std::unique_ptr<UndoableAction> action);   // runs it; on success it becomes undoable
    bool canUndo(int userId) const;
    std::string pendingLabel() const;
    Result undo(int userId);
    void expire(const Time& now);   // commits the pending action once its window has passed
    void commitAll();               // before an account is deleted or a backup is restored

private:
    Services& s_;
    std::unique_ptr<UndoableAction> pending_;
    Time until_;
};
