#include "timer.h"

#include <thread>
#include "utils/logger.h"

void Time::delay(const float seconds) {

    Logger::info("Main thread on sleep for: {} seconds", seconds);

    std::this_thread::sleep_for(
        std::chrono::duration<float>(seconds)
    );
}

void Time::delay_ms(const unsigned int milliseconds) {

    Logger::info("Main thread on sleep for: {} ms", milliseconds);

    std::this_thread::sleep_for(
        std::chrono::milliseconds(milliseconds)
    );
}