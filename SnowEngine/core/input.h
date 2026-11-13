#pragma once

#include <array>
#include <cstdint>

#include "window.h"

constexpr unsigned int TOTAL_KEYS   = 349U;
constexpr unsigned int TOTAL_CLICKS = 8U;

class Input {

public:

    static bool init(GLFWwindow* window);
    static void update();

    static void track_mouse(GLFWwindow* window);

    static bool isKeyPressed (const int key) { return  curr_key[key]; }
    static bool isKeyDown    (const int key) { return  curr_key[key] && !prev_key[key]; }
    static bool isKeyReleased(const int key) { return !curr_key[key] &&  prev_key[key]; }

    static bool isMouseButtonPressed (const uint32_t button) { return  curr_click[button]; }
    static bool isMouseButtonDown    (const uint32_t button) { return  curr_click[button] && !prev_click[button]; }
    static bool isMouseButtonReleased(const uint32_t button) { return !curr_click[button] &&  prev_click[button]; }

    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void mouseButton_callback(GLFWwindow* window, int button, int action, int mods);
    static void scroll_callback(GLFWwindow* window, double offset_x, double offset_y);

private:

    inline static std::array <bool, TOTAL_KEYS> prev_key {};
    inline static std::array <bool, TOTAL_KEYS> curr_key {};

    inline static std::array <bool, TOTAL_CLICKS> prev_click {};
    inline static std::array <bool, TOTAL_CLICKS> curr_click {};

    static float cursor_dx;
    static float cursor_dy;

    static float scroll_offset;
};