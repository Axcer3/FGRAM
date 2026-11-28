#pragma once
#include <iosfwd>
#include <string>

// A campus roll number in the format set by the instructor, e.g. "i26-1234":
// a campus letter (k, l, p, i, f, m), the two-digit admission year, a dash and a
// four-digit serial. A value class that validates itself (X1), like Time (P7).
class RollNumber {
public:
    RollNumber() = default;
    explicit RollNumber(const std::string& text);

    static bool isValid(const std::string& text);
    static std::string normalise(const std::string& text);  // removes spaces, lower-cases

    bool valid() const { return valid_; }
    const std::string& str() const { return text_; }
    int admissionYear() const;  // 2026 for "i26-1234", 0 when invalid
    std::string campus() const; // "Islamabad", "Lahore", ... or ""

    friend bool operator==(const RollNumber& a, const RollNumber& b);
    friend bool operator!=(const RollNumber& a, const RollNumber& b);
    friend bool operator<(const RollNumber& a, const RollNumber& b);
    friend std::ostream& operator<<(std::ostream& os, const RollNumber& r);

private:
    std::string text_;
    bool valid_ = false;
};
