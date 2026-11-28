#include "services/ConfigFile.h"

#include <vector>

#include "core/ConfigEntry.h"

void ConfigFile::load() {
    values_.clear();
    for (const ConfigEntry& e : files_.readAll<ConfigEntry>(kFile))
        if (!e.isComment()) values_[e.key()] = e.value();
}

bool ConfigFile::save() const {
    std::vector<ConfigEntry> lines;
    lines.push_back(ConfigEntry::comment("FASTagram settings - you may edit this file while the program is closed"));
    for (const auto& kv : values_) lines.emplace_back(kv.first, kv.second);
    return files_.writeAll(kFile, lines);
}

std::string ConfigFile::get(const std::string& key, const std::string& fallback) const {
    auto it = values_.find(key);
    return it == values_.end() ? fallback : it->second;
}

int ConfigFile::getInt(const std::string& key, int fallback) const {
    auto it = values_.find(key);
    if (it == values_.end()) return fallback;
    try {
        return std::stoi(it->second);
    } catch (...) {
        return fallback;
    }
}

bool ConfigFile::getBool(const std::string& key, bool fallback) const {
    auto it = values_.find(key);
    if (it == values_.end()) return fallback;
    return it->second == "1" || it->second == "true" || it->second == "dark" || it->second == "yes";
}

ConfigFile& ConfigFile::set(const std::string& key, const std::string& value) {
    values_[key] = value;
    return *this;
}

ConfigFile& ConfigFile::set(const std::string& key, int value) { return set(key, std::to_string(value)); }

ConfigFile& ConfigFile::set(const std::string& key, bool value) { return set(key, std::string(value ? "1" : "0")); }

ConfigFile& ConfigFile::setDefault(const std::string& key, const std::string& value) {
    if (values_.find(key) == values_.end()) values_[key] = value;
    return *this;
}
