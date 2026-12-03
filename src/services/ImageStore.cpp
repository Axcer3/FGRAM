#include "services/ImageStore.h"

#include <algorithm>
#include <filesystem>

#include "core/TextUtil.h"
#include "core/Time.h"

namespace fs = std::filesystem;

ImageStore::ImageStore(std::string folder) : folder_(std::move(folder)) {}

std::string ImageStore::importFile(const std::string &sourcePath)
{
    std::error_code ec;
    fs::path src(sourcePath);
    std::string ext = TextUtil::lower(src.extension().string());
    if (ext != ".png" && ext != ".jpg" && ext != ".jpeg" && ext != ".bmp")
        return "";
    if (!fs::exists(src, ec))
        return "";
    fs::create_directories(folder_, ec);
    if (owns(fs::path(sourcePath).generic_string()))
        return fs::path(sourcePath).generic_string(); // already ours
    std::string name = "img_" + std::to_string(Time::now().seconds()) + "_" + std::to_string(++counter_) + ext;
    fs::path dst = fs::path(folder_) / name;
    fs::copy_file(src, dst, fs::copy_options::overwrite_existing, ec);
    return ec ? "" : dst.generic_string();
}

bool ImageStore::owns(const std::string &name) const
{
    return TextUtil::startsWith(fs::path(name).generic_string(), fs::path(folder_).generic_string() + "/");
}

void ImageStore::removeUnused(const std::vector<std::string> &names,
                              const std::function<bool(const std::string &)> &stillUsed)
{
    for (const auto &name : names)
    {
        if (!owns(name) || stillUsed(name))
            continue; // generated pictures and the person's own files stay
        std::error_code ec;
        fs::remove(name, ec);
    }
}

std::vector<std::string> ImageStore::storedFiles() const
{
    std::vector<std::string> out;
    std::error_code ec;
    if (!fs::exists(folder_, ec))
        return out;
    for (const auto &e : fs::directory_iterator(folder_, ec))
        if (e.is_regular_file())
            out.push_back(e.path().generic_string());
    std::sort(out.begin(), out.end());
    return out;
}

std::vector<std::string> ImageStore::storedNames() const
{
    std::vector<std::string> out;
    for (const auto &f : storedFiles())
        out.push_back(fs::path(f).filename().string());
    return out;
}
