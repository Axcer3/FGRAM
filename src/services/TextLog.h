#pragma once

#include <string>
#include <vector>
#include <utility>

#include "core/LogEntry.h"
#include "services/FileManager.h"

class TextLog {
public:

    TextLog(const FileManager& files, std::string name)
        : files_(files)
    {
        name_ = name;
    }

    virtual ~TextLog() = default;

    void append(const LogEntry& entry) const;

    std::vector<LogEntry> entries() const;

    std::vector<std::string> lines() const;

    const std::string& name() const
    {
        return name_;
    }

protected:

    const FileManager& files() const
    {
        return files_;
    }

private:

    const FileManager& files_;
    std::string name_;
};
