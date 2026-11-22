#include "input.h"

double Input::cursor_dx = 0.0;
double Input::cursor_dy = 0.0;

double Input::scroll_offset = 0.0;

GLFWwindow* Input::windowContext = nullptr;

bool Input::init(GLFWwindow* window) {

    windowContext = window;

    glfwSetKeyCallback(window, key_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetMouseButtonCallback(window, mouseButton_callback);
    glfwSetCursorPosCallback(window, cursorPos_callback);

    return true;
}

void Input::update() {

    prev_key   = curr_key;
    prev_click = curr_click;

    cursor_dx = 0.0;
    cursor_dy = 0.0;
}

void Input::hideCursor(const bool hide) {

    hide?
        glfwSetInputMode(windowContext, GLFW_CURSOR, GLFW_CURSOR_DISABLED):
        glfwSetInputMode(windowContext, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void Input::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {

    if (key < 0 || key >= GLFW_KEY_LAST) return;

    if (action == GLFW_PRESS) curr_key[key] = true;
    else if (action == GLFW_RELEASE) curr_key[key] = false;
}

void Input::mouseButton_callback(GLFWwindow* window, int button, int action, int mods) {

    if (button < 0 || button >= GLFW_MOUSE_BUTTON_LAST) return;

    if (action == GLFW_PRESS) curr_click[button] = true;
    else if (action == GLFW_RELEASE) curr_click[button] = false;

    // ImGui_ImplGlfw_MouseButtonCallback(window, button, action, mods);
}

void Input::scroll_callback(GLFWwindow* window, double offset_x, double offset_y) {
    
    scroll_offset = offset_y;
}

void Input::cursorPos_callback(GLFWwindow* window, double pos_x, double pos_y) {

    static double prev_x = pos_x;
    static double prev_y = pos_y;

    cursor_dx = pos_x - prev_x;
    cursor_dy = pos_y - prev_y;

    prev_x = pos_x;
    prev_y = pos_y;
}