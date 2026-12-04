#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "log.h"
#include "shader.h"
#include "window.h"
#include "input.h"
#include "mesh.h"

int main() {
    Window window(1280, 720, "Omega Engine");
    Input::init(window.getNativeWindow());

    {
        // Сборка шейдеров
        Shader cubeShader("shaders/cube.vert", "shaders/cube.frag");
        auto cube = Mesh::createCube();

        // Главный цикл
        while (!window.shouldClose()) {
            window.pollEvents();
            Input::update();

            if (Input::isKeyDown(Key::Escape))
                window.close();

            window.clear();

            cubeShader.use();

            // 1. Матрица модели (вращаем куб со временем)
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::rotate(model, window.getTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

            // 2. Матрица вида (отодвигаем камеру на 3 единицы назад по оси Z)
            glm::mat4 view = glm::mat4(1.0f);
            view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));

            auto [w, h] = window.getFramebufferSize();
            // 3. Матрица проекции (угол обзора 45 градусов, соотношение сторон 1280/720)
            glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)w / (float)h, 0.1f, 100.0f);

            // Передаем матрицы в шейдер
            cubeShader.setMat4("model", model);
            cubeShader.setMat4("view", view);
            cubeShader.setMat4("projection", projection);

            cube->draw();

            window.swapBuffers();
        }
    }

    return 0;
}
