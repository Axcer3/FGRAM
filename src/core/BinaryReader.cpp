#include "core/BinaryReader.h"

namespace {
constexpr int32_t kMaxLength = 16 * 1024 * 1024;  // sanity limit for corrupt files
}

bool BinaryReader::take(void* dst, std::size_t n) {
    if (!ok_) return false;
    in_.read(static_cast<char*>(dst), static_cast<std::streamsize>(n));
    if (static_cast<std::size_t>(in_.gcount()) != n) {
        ok_ = false;
        return false;
    }
    return true;
}

int32_t BinaryReader::readInt() {
    int32_t v = 0;
    take(&v, sizeof v);
    return v;
}

int64_t BinaryReader::readInt64() {
    int64_t v = 0;
    take(&v, sizeof v);
    return v;
}

bool BinaryReader::readBool() {
    char c = 0;
    take(&c, 1);
    return c != 0;
}

std::string BinaryReader::readString() {
    int32_t n = readInt();
    if (!ok_ || n < 0 || n > kMaxLength) {
        ok_ = false;
        return "";
    }
    std::string s(static_cast<std::size_t>(n), '\0');
    if (n > 0) take(&s[0], static_cast<std::size_t>(n));
    return ok_ ? s : std::string();
}

Time BinaryReader::readTime() { return Time(readInt64()); }

std::vector<int> BinaryReader::readInts() {
    int32_t n = readInt();
    std::vector<int> v;
    if (!ok_ || n < 0 || n > kMaxLength) {
        ok_ = false;
        return v;
    }
    for (int32_t i = 0; i < n && ok_; ++i) v.push_back(readInt());
    return v;
}

std::vector<std::string> BinaryReader::readStrings() {
    int32_t n = readInt();
    std::vector<std::string> v;
    if (!ok_ || n < 0 || n > kMaxLength) {
        ok_ = false;
        return v;
    }
    for (int32_t i = 0; i < n && ok_; ++i) v.push_back(readString());
    return v;
}
