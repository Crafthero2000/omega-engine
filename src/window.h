#pragma once
#include <glm/glm.hpp>
#include <string>

struct GLFWwindow;

class Window {
    public:
        Window(int w, int h, const std::string& title);
        ~Window();

        struct FramebufferSize { int width; int height; };
        FramebufferSize getFramebufferSize() const;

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
