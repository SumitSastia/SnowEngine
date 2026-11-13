#pragma once

#include <string>

/* @return Content of a file in string format. */
std::string loadFile(const std::string& path);

/*
replaces #include with header's content.
@return Content of a file in string format.
*/
std::string loadFilePreprocess(const std::string& path);

/* Writes string content to a text file. */
// bool writeFile(const std::string& path, const std::string& content);