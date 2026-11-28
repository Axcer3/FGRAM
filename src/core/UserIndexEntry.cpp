#include "core/UserIndexEntry.h"

#include <istream>
#include <ostream>
#include <sstream>

#include "core/TextUtil.h"

UserIndexEntry::UserIndexEntry(std::string username, std::string rollNumber, int id)
    : username_(std::move(username)), roll_(rollNumber.empty() ? "-" : std::move(rollNumber)), id_(id) {}

std::ostream& operator<<(std::ostream& os, const UserIndexEntry& e) {
    return os << e.username_ << ", " << e.roll_ << ", " << e.id_;
}

std::istream& operator>>(std::istream& is, UserIndexEntry& e) {
    std::string line;
    if (!std::getline(is, line)) return is;
    std::stringstream ss(line);
    std::string name, roll, id;
    if (!std::getline(ss, name, ',') || !std::getline(ss, roll, ',') || !std::getline(ss, id)) {
        is.setstate(std::ios::failbit);
        return is;
    }
    e.username_ = TextUtil::trim(name);
    e.roll_ = TextUtil::trim(roll);
    try {
        e.id_ = std::stoi(TextUtil::trim(id));
    } catch (...) {
        e.id_ = 0;
    }
    if (e.username_.empty() || e.id_ <= 0) is.setstate(std::ios::failbit);
    return is;
}
