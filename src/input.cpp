#include <GLFW/glfw3.h>
#include "input.h"

GLFWwindow* Input::window = nullptr;
std::array<bool, Input::MAX_KEYS> Input::currentKeys{};
std::array<bool, Input::MAX_KEYS> Input::previousKeys{};

void Input::init(GLFWwindow* win) {
    window = win;
}

void Input::update() {
    if (!window) return;
    previousKeys = currentKeys;

    for (int i = 32; i < MAX_KEYS; ++i) {
        currentKeys[i] = (glfwGetKey(window, i) == GLFW_PRESS);
    }
}

bool Input::isKeyHeld(Key key) {
    return currentKeys[(int)key];
}

bool Input::isKeyDown(Key key) {
    return currentKeys[(int)key] && !previousKeys[(int)key];
}

bool Input::isKeyUp(Key key) {
    return previousKeys[(int)key] && !currentKeys[(int)key];
}
