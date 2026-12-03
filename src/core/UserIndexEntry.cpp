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

std::istream& operator>>(std::istream& is, UserIndexEntry& e) {
    std::string line;

    if (!std::getline(is, line)) {
        return is;
    }

    std::stringstream ss(line);
    std::string name, roll, id;

    if (!std::getline(ss, name, ',') ||
        !std::getline(ss, roll, ',') ||
        !std::getline(ss, id)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    e.username_ = TextUtil::trim(name);
    e.roll_ = TextUtil::trim(roll);

    // Read the ID as an integer.
    std::stringstream idStream(TextUtil::trim(id));

    e.id_ = 0;

    if (!(idStream >> e.id_)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    // Reject extra characters after the ID.
    char extra;
    if (idStream >> extra) {
        is.setstate(std::ios::failbit);
        return is;
    }

    if (e.username_.empty() || e.id_ <= 0) {
        is.setstate(std::ios::failbit);
    }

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
