#include "stringUtils.h"

#include "logger.h"

std::string getFileName(const std::string& path) {

    if (path.empty()) {
        Logger::abort("getFileName() has empty string as its parameter!");
    }

    const std::size_t start = path.find_last_of('/') + 1;
    const std::size_t end   = path.find_last_of('.');

    return path.substr(start, end - start);
}

std::string getParentPath(const std::string& path) {

    if (path.empty()) {
        Logger::abort("getParentPath() has empty string as its parameter!");
    }

    const std::size_t end = path.find_last_of('/') + 1;

    return path.substr(0, end);
}