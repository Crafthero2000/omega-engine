#pragma once
#include <array>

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
        static void update();

        static bool isKeyHeld(Key key);
        static bool isKeyDown(Key key);
        static bool isKeyUp(Key key);
    private:
        static GLFWwindow* window;
        static constexpr int MAX_KEYS = 512;
        static std::array<bool, MAX_KEYS> currentKeys;
        static std::array<bool, MAX_KEYS> previousKeys;
};
