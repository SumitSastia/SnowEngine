#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

constexpr unsigned int WINDOW_W = 1280U;
constexpr unsigned int WINDOW_H = 720U;

class Window {

public:

    bool init();
    void terminate();

    void toggleVsync(const bool vsync);

    GLFWwindow* getWindow() const { return window; }

private:

    GLFWwindow*  window;
    GLFWmonitor* monitor;
};