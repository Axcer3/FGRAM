#include "core/Session.h"
using namespace std;

Session& Session::instance() {
    static Session s;
    return s;
}

void Session::login(int userId) {
    userId_ = userId;
    remember(userId);
}

void Session::remember(int userId) {
    for (int i = 0; i < (int)remembered_.size(); i++)
        if (remembered_[i] == userId) return;
    remembered_.push_back(userId);
}

void Session::forget(int userId) {
    for (int i = 0; i < (int)remembered_.size(); i++) {
        if (remembered_[i] == userId) {
            remembered_.erase(remembered_.begin() + i);
            break;
        }
    }
    if (userId_ == userId) userId_ = 0;
}   