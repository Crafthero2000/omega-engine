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
        void close();
        void setTitle(const std::string& title);
        float getTime();
        void clear();

        GLFWwindow* getNativeWindow() const { return window; }

    private:
        GLFWwindow* window = nullptr;
};
