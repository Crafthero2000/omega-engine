#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "window.h"
#include "log.h"

Window::Window(int width, int height, const std::string& title) {
    if (!glfwInit()) {
            logErr("Ошибка инициализации GLFW");
            return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        logErr("Не удалось создать окно!");
        return;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        logErr("Ошибка инициализации GLAD");
        return;
    }

    glEnable(GL_DEPTH_TEST);
}

Window::~Window() {
    if (window) glfwDestroyWindow(window);
    glfwTerminate();
}

bool Window::shouldClose() const { return glfwWindowShouldClose(window); }

void Window::swapBuffers() { glfwSwapBuffers(window); }

void Window::pollEvents() { glfwPollEvents(); }

void Window::close() { glfwSetWindowShouldClose(window, true); }

void Window::setTitle(const std::string& title) { glfwSetWindowTitle(window, title.c_str()); }

float Window::getTime() { return (float)glfwGetTime(); }
void Window::clear() {
    glClearColor(0.1f, 0.12f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
