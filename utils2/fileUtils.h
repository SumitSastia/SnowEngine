#pragma once

#include <string>

/* @return Content of a file in string format. */
std::string loadFile(const char* path);

/*
replaces #include with header's content.
@return Content of a file in string format.
*/
std::string loadFilePreprocess(const char* path);