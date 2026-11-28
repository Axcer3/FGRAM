#pragma once

// A1-A6 ownership: anything that keeps records belonging to an account. Each manager that
// owns such records implements it, and Services keeps the list of them - the ownership map.
// Deleting an account asks every owner in that map to remove what the account owned; the
// records are unique_ptrs, so erasing them runs their destructors and frees them. Nothing in
// UserManager needs a hand-written list of what to delete, and a new manager only registers.
class AccountDataOwner {
public:
    virtual ~AccountDataOwner() = default;
    virtual void removeAllFor(int accountId) = 0;
};
