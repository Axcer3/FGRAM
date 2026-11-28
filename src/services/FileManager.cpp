#include "services/FileManager.h"

#include <algorithm>
#include <filesystem>
#include <functional>

namespace fs = std::filesystem;

FileManager::FileManager(std::string dataDir) : dataDir_(std::move(dataDir)) {}

std::string FileManager::path(const std::string& name) const { return dataDir_ + "/" + name; }

bool FileManager::exists(const std::string& name) const {
    std::error_code ec;
    return fs::exists(path(name), ec);
}

void FileManager::makeFolder(const std::string& dir) const {
    std::error_code ec;
    fs::create_directories(dir, ec);
}

bool FileManager::replaceFile(const std::string& name, const std::string& text) const {
    makeFolder();
    std::string target = path(name), tmp = target + ".tmp";
    {
        std::ofstream f(tmp, std::ios::trunc);
        if (!f) return false;
        f << text;
        if (!f) return false;
    }
    std::error_code ec;
    fs::rename(tmp, target, ec);
    if (ec) {  // some platforms refuse to rename over an existing file
        fs::remove(target, ec);
        fs::rename(tmp, target, ec);
    }
    return !ec;
}

void FileManager::setAside(const std::string& name) const {
    std::error_code ec;
    fs::copy_file(path(name), path(name) + ".corrupt", fs::copy_options::overwrite_existing, ec);
    fs::remove(path(name), ec);
}

bool FileManager::copyFiles(const std::string& fromDir, const std::string& toDir,
                            const std::vector<std::string>& names) const {
    std::error_code ec;
    makeFolder(toDir);
    bool ok = true;
    for (const auto& n : names) {
        fs::path from = fs::path(fromDir) / n, to = fs::path(toDir) / n;
        if (!fs::exists(from, ec)) continue;
        if (fs::is_directory(from, ec)) {
            fs::create_directories(to, ec);
            fs::copy(from, to, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
        } else {
            fs::copy_file(from, to, fs::copy_options::overwrite_existing, ec);
        }
        if (ec) ok = false;
    }
    return ok;
}

std::vector<std::string> FileManager::subfolders(const std::string& dir) const {
    std::vector<std::string> out;
    std::error_code ec;
    if (!fs::exists(dir, ec)) return out;
    for (const auto& e : fs::directory_iterator(dir, ec))
        if (e.is_directory()) out.push_back(e.path().filename().string());
    std::sort(out.begin(), out.end(), std::greater<std::string>());
    return out;
}

std::vector<std::string> FileManager::fileNames(const std::string& dir) const {
    std::vector<std::string> out;
    std::error_code ec;
    if (!fs::exists(dir, ec)) return out;
    for (const auto& e : fs::directory_iterator(dir, ec))
        if (e.is_regular_file()) out.push_back(e.path().filename().string());
    std::sort(out.begin(), out.end());
    return out;
}
