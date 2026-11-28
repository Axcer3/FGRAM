#include "core/DataFileError.h"

DataFileError::DataFileError(const std::string& file, const std::string& reason)
    : std::runtime_error(file + ": " + reason), file_(file) {}
