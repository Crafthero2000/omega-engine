#pragma once
#include <string>

struct GLFWwindow;

class Window {
    public:
        Window(int width, int height, const std::string& title);
        ~Window();

        bool shouldClose() const;
        void swapBuffers();
        void pollEvents();

        GLFWwindow* getNativeWindow() const { return window; }

    private:
        GLFWwindow* window = nullptr;
};
