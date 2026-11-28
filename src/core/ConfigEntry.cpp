#include "core/ConfigEntry.h"

#include <istream>
#include <ostream>

#include "core/TextUtil.h"

ConfigEntry::ConfigEntry(std::string key, std::string value) : key_(std::move(key)), value_(std::move(value)) {}

ConfigEntry ConfigEntry::comment(const std::string& text) {
    ConfigEntry e;
    e.key_ = "# " + text;
    e.comment_ = true;
    return e;
}

std::ostream& operator<<(std::ostream& os, const ConfigEntry& e) {
    if (e.comment_) return os << e.key_;
    return os << e.key_ << '=' << e.value_;
}

std::istream& operator>>(std::istream& is, ConfigEntry& e) {
    std::string line;
    if (!std::getline(is, line)) return is;
    line = TextUtil::trim(line);
    e = ConfigEntry();
    if (!line.empty() && line[0] == '#') {
        e.key_ = line;
        e.comment_ = true;
        return is;
    }
    auto eq = line.find('=');
    if (eq == std::string::npos || eq == 0) {
        is.setstate(std::ios::failbit);
        return is;
    }
    e.key_ = TextUtil::trim(line.substr(0, eq));
    e.value_ = TextUtil::trim(line.substr(eq + 1));
    return is;
}
