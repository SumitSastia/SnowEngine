#pragma once

#include <chrono>

using engine_clock      = std::chrono::steady_clock;
using engine_time_unit  = std::chrono::microseconds;
using engine_clock_time = std::chrono::steady_clock::time_point;

constexpr std::string unit = "us";

class Time {

public:

    static void delay(const float seconds);
    static void delay_ms(const unsigned int milliseconds);
};

class Timer {

public:

    Timer() {
        startTime = engine_clock::now();
    }

    void restart() {
        startTime = engine_clock::now();
    }

    void startInterval() { 
        intervalTime = engine_clock::now();
    }

    // const std::string endInterval() {

    //     const engine_clock_time stopTime = engine_clock::now();
    //     const engine_time_unit  duration = std::chrono::duration_cast<engine_time_unit>(stopTime - intervalTime);

    //     intervalTime = stopTime;
    //     return (std::to_string(duration.count()) + unit);
    // }

    // const std::string end() {

    //     const engine_clock_time stopTime = engine_clock::now();
    //     const engine_time_unit  duration = std::chrono::duration_cast<engine_time_unit>(stopTime - startTime);

    //     return (std::to_string(duration.count()) + unit);
    // }

    const int64_t endInterval() {

        const engine_clock_time stopTime = engine_clock::now();
        const engine_time_unit  duration = std::chrono::duration_cast<engine_time_unit>(stopTime - intervalTime);

        intervalTime = stopTime;
        return duration.count();
    }

    const int64_t end() {

        const engine_clock_time stopTime = engine_clock::now();
        const engine_time_unit  duration = std::chrono::duration_cast<engine_time_unit>(stopTime - startTime);

        return duration.count();
    }

    static Timer& getGlobal() {

        static Timer instance {};
        return instance;
    }

private:

    engine_clock_time startTime;
    engine_clock_time intervalTime;
};