#include "core/TextFileError.h"

TextFileError::TextFileError(const std::string& file, int line, const std::string& reason)
    : std::runtime_error(file + " line " + std::to_string(line) + ": " + reason), file_(file), line_(line) {}
