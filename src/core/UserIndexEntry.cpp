#include "core/UserIndexEntry.h"

#include <istream>
#include <ostream>
#include <sstream>
#include <string>

#include "core/TextUtil.h"
using namespace std;

UserIndexEntry::UserIndexEntry(string username, string rollNumber, int id)
    : username_(move(username)),
      roll_(rollNumber.empty() ? "-" : move(rollNumber)),
      id_(id) {}

ostream& operator<<(ostream& os, const UserIndexEntry& e) {
    return os << e.username_ << ", " << e.roll_ << ", " << e.id_;
}

istream& operator>>(istream& is, UserIndexEntry& e) {
    string line;
    if (!getline(is, line)) return is;

    stringstream ss(line);
    string name, roll, idStr;

    if (!getline(ss, name, ',') ||
        !getline(ss, roll, ',') ||
        !getline(ss, idStr)) {
        is.setstate(ios::failbit);
        return is;
    }

    e.username_ = TextUtil::trim(name);
    e.roll_     = TextUtil::trim(roll);

    try {
        e.id_ = stoi(TextUtil::trim(idStr));
    } catch (...) {
        e.id_ = 0;
    }

    if (e.username_.empty() || e.id_ <= 0)
        is.setstate(ios::failbit);

    return is;
}   