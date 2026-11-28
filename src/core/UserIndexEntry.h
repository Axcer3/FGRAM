#pragma once
#include <iosfwd>
#include <string>

// One line of users_index.txt: "username, roll number, Id". Accounts without a roll
// number (faculty, societies, admin, bot) store "-". Login finds an account's Id here
// without reading every account record.
class UserIndexEntry {
public:
    UserIndexEntry() = default;
    UserIndexEntry(std::string username, std::string rollNumber, int id);

    const std::string& username() const { return username_; }
    const std::string& rollNumber() const { return roll_; }
    int id() const { return id_; }

    friend std::ostream& operator<<(std::ostream& os, const UserIndexEntry& e);
    friend std::istream& operator>>(std::istream& is, UserIndexEntry& e);   // fails on a malformed line

private:
    std::string username_;
    std::string roll_ = "-";
    int id_ = 0;
};
