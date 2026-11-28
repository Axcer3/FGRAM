#pragma once
#include <iosfwd>
#include <string>

// One line of config.txt: "key=value". Lines starting with '#' are comments a person may add.
class ConfigEntry {
public:
    ConfigEntry() = default;
    ConfigEntry(std::string key, std::string value);
    static ConfigEntry comment(const std::string& text);   // "# text"

    const std::string& key() const { return key_; }
    const std::string& value() const { return value_; }
    bool isComment() const { return comment_; }

    friend std::ostream& operator<<(std::ostream& os, const ConfigEntry& e);
    friend std::istream& operator>>(std::istream& is, ConfigEntry& e);   // fails on a line without '='

private:
    std::string key_;
    std::string value_;
    bool comment_ = false;
};
