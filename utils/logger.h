#include <iostream>
#include <format>

#include <fstream>
#include <string>

class Logger {

public:

    static bool initialize() {

        logFile.open("../logs/engine.log", std::ios::out | std::ios::app);
        return logFile.is_open();
    }

    static void shutdown() {

        if (logFile.is_open()) {

            logFile.flush();
            logFile.close();
        }
    }

    template<typename... Args>
    static void info(std::format_string<Args...> fmt, Args&&... args) {
        
        // std::cout << "[INFO] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
        writeLog("[INFO] ", std::format(fmt, std::forward<Args>(args)...));
    }

    template<typename... Args>
    static void warn(std::format_string<Args...> fmt, Args&&... args) {

        // std::cout << "[WARNING] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
        writeLog("[WARNING] ", std::format(fmt, std::forward<Args>(args)...));
    }

    template<typename... Args>
    static void error(std::format_string<Args...> fmt, Args&&... args) {

        // std::cout << "[ERROR] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
        writeLog("[ERROR] ", std::format(fmt, std::forward<Args>(args)...));
    }

    template<typename... Args>
    static void abort(std::format_string<Args...> fmt, Args&&... args) {

        // std::cout << "[ERROR] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
        writeLog("[ERROR] ", std::format(fmt, std::forward<Args>(args)...));

        Logger::shutdown();
        std::abort();
    }

private:

    inline static std::ofstream logFile;

    static void writeLog(const std::string& type, const std::string& message) {

        const std::string log = type + message;
        std::cout << log << '\n';

        if (logFile.is_open()) {
            logFile << log << '\n';
        }
    }
};