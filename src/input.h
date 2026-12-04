#pragma once

struct GLFWwindow;

enum class Key {
    Escape = 256, // GLFW_KEY_ESCAPE
    W      = 87,  // GLFW_KEY_W
    A      = 65,  // GLFW_KEY_A
    S      = 83,  // GLFW_KEY_S
    D      = 68,  // GLFW_KEY_D
    Space  = 32   // GLFW_KEY_SPACE
};

class Input {
    public:
        static void init(GLFWwindow* win);
        static bool isKeyPressed(Key key);
    private:
        static GLFWwindow* window;
};
