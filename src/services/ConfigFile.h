#pragma once
#include <map>
#include <string>

#include "services/FileManager.h"

// config.txt (section 5): the theme, the window size, the next free Id of each record kind and
// the usage limit. A person may edit it; it is read before anything else. The lines are
// ConfigEntry records, read and written by FileManager.
class ConfigFile {
public:
    static constexpr const char* kFile = "config.txt";

    explicit ConfigFile(const FileManager& files) : files_(files) {}

    void load();          // throws TextFileError when a line is not "key=value"
    bool save() const;

    std::string get(const std::string& key, const std::string& fallback = "") const;
    int getInt(const std::string& key, int fallback) const;
    bool getBool(const std::string& key, bool fallback) const;

    ConfigFile& set(const std::string& key, const std::string& value);  // chainable
    ConfigFile& set(const std::string& key, int value);
    ConfigFile& set(const std::string& key, bool value);
    ConfigFile& setDefault(const std::string& key, const std::string& value);   // only when missing

private:
    const FileManager& files_;
    std::map<std::string, std::string> values_;
};
