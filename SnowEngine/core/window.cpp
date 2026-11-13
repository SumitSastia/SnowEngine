#include <iostream>

#include "window.h"
#include <glad/glad.h>

bool Window::init() {

    if (glfwInit() != GLFW_TRUE) {

        std::cerr << "ERROR::UNABLE TO INITIALIZE GLFW!\n" ;
        return false;
    }

    // OpenGL Configurations //
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Anti-Aliasing
    glfwWindowHint(GLFW_SAMPLES, 4);

    // Monitor //

    monitor = glfwGetPrimaryMonitor();

    if (!monitor) {

        std::cerr << "ERROR::UNABLE TO GET PRIMARY MONITOR!\n" ;
        return false;
    }

    // Window //

    window = glfwCreateWindow(
        WINDOW_W, WINDOW_H,
        "SnowEngine 1.0",
        nullptr, nullptr
    );

    if (!window) {

        std::cerr << "ERROR::UNABLE TO INITIALIZE WINDOW!\n" ;
        return false;
    }

    glfwMakeContextCurrent(window);

    // GLAD //

    if (!gladLoadGL()) {

        std::cerr << "ERROR::UNABLE TO LOAD OPENGL (GLAD)!\n" ;
        return false;
    }

    // gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    // Window Configurations //

    const GLFWvidmode* videoMode = glfwGetVideoMode(monitor);

    const unsigned int win_Xpos = (videoMode->width  - WINDOW_W) / 2;
    const unsigned int win_Ypos = (videoMode->height - WINDOW_H) / 2;

    glfwSetWindowPos(window, win_Xpos, win_Ypos);
    glfwSetWindowAttrib(window, GLFW_RESIZABLE, GLFW_FALSE);

    // Frame
    int frameWidth, frameHeight;
    glfwGetFramebufferSize(window, &frameWidth, &frameHeight);
    glViewport(0, 0, frameWidth, frameHeight);

    return true;
}

void Window::toggleVsync(const bool vsync) {
    glfwSwapInterval(vsync);
}

void Window::terminate() {
    
    glfwDestroyWindow(window);
    glfwTerminate();
}