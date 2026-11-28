#pragma once
#include <string>

using namespace std;
class RollNumber {
public:
    RollNumber() = default;
    explicit RollNumber(const string& text);

    static bool isValid(const string& text);
    static string normalise(const string& text);  // trims, upper-cases

    bool valid() const { return valid_; }
    const string& str() const { return text_; }
    int admissionYear() const;  // 2023 for "23K-0001", 0 when invalid
    string campus() const; // "Karachi", "Lahore", ... or ""

    bool operator==(const RollNumber& o) const { return text_ == o.text_; }
    bool operator!=(const RollNumber& o) const { return text_ != o.text_; }

private:
    string text_;
    bool valid_ = false;
};