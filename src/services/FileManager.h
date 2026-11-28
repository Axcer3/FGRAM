#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "core/TextFileError.h"

// The one class that owns the data folder and the text formats of the whole program (D2, D4).
// Every text file is a list of records; each record type (ConfigEntry, UserIndexEntry,
// TagEntry, LogEntry, ReportEntry, ProfileSummary) writes and reads itself through the
// non-member stream operators << and >>, so FileManager never needs to know a format.
// A line that cannot be read raises TextFileError; the startup check handles it.
class FileManager {
public:
    explicit FileManager(std::string dataDir);

    const std::string& dataDir() const { return dataDir_; }
    std::string path(const std::string& name) const;     // data/<name>
    bool exists(const std::string& name) const;

    // Reads every record of a text file. A missing file gives an empty list.
    template <class T>
    std::vector<T> readAll(const std::string& name) const {
        std::vector<T> out;
        std::ifstream f(path(name));
        std::string line;
        int lineNo = 0;
        while (std::getline(f, line)) {
            ++lineNo;
            if (line.find_first_not_of(" \t\r") == std::string::npos) continue;   // blank lines are fine
            std::istringstream ls(line);
            T record;
            if (!(ls >> record)) throw TextFileError(name, lineNo, "cannot read \"" + line + "\"");
            out.push_back(record);
        }
        return out;
    }

    // Replaces a text file: written to a temporary file first, then renamed over the old one.
    template <class T>
    bool writeAll(const std::string& name, const std::vector<T>& records) const {
        std::ostringstream out;
        for (const T& r : records) out << r << '\n';
        return replaceFile(name, out.str());
    }

    // Adds one record at the end of an append-only file (activity.log, reports.txt).
    template <class T>
    bool append(const std::string& name, const T& record) const {
        makeFolder();
        std::ofstream f(path(name), std::ios::app);
        if (!f) return false;
        f << record << '\n';
        return static_cast<bool>(f);
    }

    // Writes one value as a whole file, through its own << (export_<name>.txt).
    template <class T>
    bool writeValue(const std::string& name, const T& value) const {
        std::ostringstream out;
        out << value;
        return replaceFile(name, out.str());
    }

    // Moves a damaged file aside as <name>.corrupt so a fresh one can be written.
    void setAside(const std::string& name) const;

    // Backups (D4): copies the named files and folders from one folder to another.
    bool copyFiles(const std::string& fromDir, const std::string& toDir, const std::vector<std::string>& names) const;
    std::vector<std::string> subfolders(const std::string& dir) const;   // newest name first
    std::vector<std::string> fileNames(const std::string& dir) const;    // plain files, by name
    void makeFolder(const std::string& dir) const;
    void makeFolder() const { makeFolder(dataDir_); }

private:
    bool replaceFile(const std::string& name, const std::string& text) const;
    std::string dataDir_;
};
