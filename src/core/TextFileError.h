#pragma once
#include <stdexcept>
#include <string>

// Raised when a text file cannot be understood: a line that does not match the format
// of that file. FileManager throws it with the file name and line number; the startup
// check catches every one of them in one place and reports it (D2, D3).
class TextFileError : public std::runtime_error {
public:
    TextFileError(const std::string& file, int line, const std::string& reason);
    const std::string& file() const { return file_; }
    int line() const { return line_; }

private:
    std::string file_;
    int line_;
};
