#include "input.h"

float Input::cursor_dx = 0.0f;
float Input::cursor_dy = 0.0f;

float Input::scroll_offset = 0.0f;

bool Input::init(GLFWwindow* window) {

    glfwSetKeyCallback(window, key_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetMouseButtonCallback(window, mouseButton_callback);

    return true;
}

void Input::update() {

    prev_key   = curr_key;
    prev_click = curr_click;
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
    scroll_offset = static_cast<float>(offset_y);
}

void Input::track_mouse(GLFWwindow* window) {

    static bool mouse_click_hold = false;

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) {

        cursor_dx = 0.0f;
        cursor_dy = 0.0f;
        mouse_click_hold = false;
        return;
    }

    double pos_x;
    double pos_y;

    glfwGetCursorPos(window, &pos_x, &pos_y);

    static double prev_x = pos_x;
    static double prev_y = pos_y;

    if (!mouse_click_hold) {
        
        prev_x = pos_x;
        prev_y = pos_y;
        mouse_click_hold = true;
    }

    cursor_dx = pos_x - prev_x;
    cursor_dy = pos_y - prev_y;

    prev_x = pos_x;
    prev_y = pos_y;
}