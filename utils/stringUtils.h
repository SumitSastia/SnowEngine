#pragma once

#include <string>

/* Extracts the fileName from the filePath. */
std::string getFileName(const std::string& path);

/* @return Parent path of the file. */
std::string getParentPath(const std::string& path);