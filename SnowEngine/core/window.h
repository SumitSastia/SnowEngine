#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cstdint>

constexpr uint16_t WINDOW_W = 1280U;
constexpr uint16_t WINDOW_H = 720U;

class Window {

public:

    Window();
    ~Window();

    void toggleVsync(const bool vsync);

    GLFWwindow* getWindow() const { return window; }

    operator GLFWwindow*() { return window; } 

private:

    GLFWwindow*  window;
    GLFWmonitor* monitor;
};