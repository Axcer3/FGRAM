#include "services/ActionHistory.h"

ActionHistory::~ActionHistory() = default;

Result ActionHistory::perform(std::unique_ptr<UndoableAction> action) {
    if (!action) return Result::failure("Nothing to do.");
    Result r = action->run(s_);
    if (!r) return r;
    commitAll();   // only the latest action can be taken back
    pending_ = std::move(action);
    until_ = Time::now().plusSeconds(kWindowSeconds);
    return r;
}

bool ActionHistory::canUndo(int userId) const { return pending_ && pending_->actorId() == userId; }

std::string ActionHistory::pendingLabel() const { return pending_ ? pending_->undoLabel() : ""; }

Result ActionHistory::undo(int userId) {
    if (!canUndo(userId)) return Result::failure("Nothing to undo.");
    std::unique_ptr<UndoableAction> a = std::move(pending_);
    return a->undo(s_);
}

void ActionHistory::expire(const Time& now) {
    if (pending_ && now > until_) commitAll();
}

void ActionHistory::commitAll() {
    if (!pending_) return;
    std::unique_ptr<UndoableAction> a = std::move(pending_);
    a->commit(s_);
}
