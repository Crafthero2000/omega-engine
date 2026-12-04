#include <GLFW/glfw3.h>
#include "input.h"

GLFWwindow* Input::window = nullptr;

void Input::init(GLFWwindow* win) {
    window = win;
}

bool Input::isKeyPressed(Key key) {
    if (!window) return false;
    return glfwGetKey(window, (int)key) == GLFW_PRESS;
}
