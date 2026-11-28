#pragma once
#include <cstdint>
#include <istream>
#include <string>
#include <vector>

#include "core/Time.h"

// Reads values written by BinaryWriter. Once a read fails or a length looks
// corrupt, good() turns false and every later read returns a default value.
class BinaryReader {
public:
    explicit BinaryReader(std::istream& in) : in_(in) {}

    int32_t readInt();
    int64_t readInt64();
    bool readBool();
    std::string readString();
    Time readTime();
    std::vector<int> readInts();
    std::vector<std::string> readStrings();

    bool good() const { return ok_ && in_.good(); }
    // True when every byte of the record has been read (used for optional trailing fields).
    bool atEnd() {
        if (!ok_) return true;
        bool end = in_.peek() == std::char_traits<char>::eof();
        if (end) in_.clear();  // peeking past the end sets eofbit; the record itself is still fine
        return end;
    }

private:
    bool take(void* dst, std::size_t n);
    std::istream& in_;
    bool ok_ = true;
};
