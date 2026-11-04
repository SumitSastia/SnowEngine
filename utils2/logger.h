#include <iostream>
#include <format>

class Logger {

public:

    template<typename... Args>
    static void info(std::format_string<Args...> fmt, Args&&... args) {
        
        std::cout << "[INFO] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
    }

    template<typename... Args>
    static void warn(std::format_string<Args...> fmt, Args&&... args) {

        std::cout << "[WARNING] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
    }

    template<typename... Args>
    static void error(std::format_string<Args...> fmt, Args&&... args) {

        std::cout << "[ERROR] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
        // std::abort();
    }
};