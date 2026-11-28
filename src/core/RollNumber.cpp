#include "core/RollNumber.h"

#include <cctype>
#include <ostream>

std::string RollNumber::normalise(const std::string& text) {
    std::string out;
    for (char c : text)
        if (!std::isspace(static_cast<unsigned char>(c)))
            out += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

bool RollNumber::isValid(const std::string& raw) {
    std::string t = normalise(raw);
    if (t.size() != 8) return false;
    auto digit = [&](int i) { return std::isdigit(static_cast<unsigned char>(t[i])) != 0; };
    if (std::string("klpifm").find(t[0]) == std::string::npos) return false;   // campus letter
    if (!digit(1) || !digit(2)) return false;                                   // admission year
    if (t[3] != '-') return false;
    return digit(4) && digit(5) && digit(6) && digit(7);                        // serial
}

RollNumber::RollNumber(const std::string& text) {
    text_ = normalise(text);
    valid_ = isValid(text_);
}

int RollNumber::admissionYear() const {
    if (!valid_) return 0;
    return 2000 + (text_[1] - '0') * 10 + (text_[2] - '0');
}

std::string RollNumber::campus() const {
    if (!valid_) return "";
    switch (text_[0]) {
        case 'k': return "Karachi";
        case 'l': return "Lahore";
        case 'p': return "Peshawar";
        case 'i': return "Islamabad";
        case 'f': return "Faisalabad";
        case 'm': return "Multan";
    }
    return "";
}

bool operator==(const RollNumber& a, const RollNumber& b) { return a.text_ == b.text_; }
bool operator!=(const RollNumber& a, const RollNumber& b) { return !(a == b); }
bool operator<(const RollNumber& a, const RollNumber& b) { return a.text_ < b.text_; }
std::ostream& operator<<(std::ostream& os, const RollNumber& r) { return os << r.text_; }
