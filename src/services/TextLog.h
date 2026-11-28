#pragma once
#include <string>
#include <vector>

#include "core/LogEntry.h"
#include "services/FileManager.h"

// Base class for the append-only log files (activity.log, moderation.log). Every line is a
// LogEntry, written through FileManager. The log never keeps lines in memory.
class TextLog {
public:
    TextLog(const FileManager& files, std::string name) : files_(files), name_(std::move(name)) {}
    virtual ~TextLog() = default;

    void append(const LogEntry& entry) const;
    std::vector<LogEntry> entries() const;          // throws TextFileError on a damaged line
    std::vector<std::string> lines() const;         // the entries as text, oldest first
    const std::string& name() const { return name_; }

protected:
    const FileManager& files() const { return files_; }

private:
    const FileManager& files_;
    std::string name_;
};
