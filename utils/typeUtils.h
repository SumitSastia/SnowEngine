#pragma once

#include <cxxabi.h>
#include <cstdlib>
#include <string>

template <typename T>
std::string getTypeName() {

    int status = 0;

    char* name = abi::__cxa_demangle(

        typeid(T).name(),
        nullptr,
        nullptr,
        &status
    );

    std::string result = (status == 0 && name) ? name : typeid(T).name();
    std::free(name);

    return result;
}