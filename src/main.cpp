#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "log.h"
#include "shader.h"
#include "window.h"
#include "input.h"

int main() {
    Window window(1280, 720, "Omega Engine");
    Input::init(window.getNativeWindow());

    {
        // Сборка шейдеров
        Shader cubeShader("shaders/cube.vert", "shaders/cube.frag");

        // 36 вершин куба (6 граней по 2 треугольника). Формат: X, Y, Z, R, G, B
        float vertices[] = {
            // Задняя грань (красная)
            -0.5f, -0.5f, -0.5f,  0.9f, 0.2f, 0.2f,
             0.5f, -0.5f, -0.5f,  0.9f, 0.2f, 0.2f,
             0.5f,  0.5f, -0.5f,  0.9f, 0.2f, 0.2f,
             0.5f,  0.5f, -0.5f,  0.9f, 0.2f, 0.2f,
            -0.5f,  0.5f, -0.5f,  0.9f, 0.2f, 0.2f,
            -0.5f, -0.5f, -0.5f,  0.9f, 0.2f, 0.2f,

            // Передняя грань (зеленая)
            -0.5f, -0.5f,  0.5f,  0.2f, 0.8f, 0.3f,
             0.5f, -0.5f,  0.5f,  0.2f, 0.8f, 0.3f,
             0.5f,  0.5f,  0.5f,  0.2f, 0.8f, 0.3f,
             0.5f,  0.5f,  0.5f,  0.2f, 0.8f, 0.3f,
            -0.5f,  0.5f,  0.5f,  0.2f, 0.8f, 0.3f,
            -0.5f, -0.5f,  0.5f,  0.2f, 0.8f, 0.3f,

            // Левая грань (синяя)
            -0.5f,  0.5f,  0.5f,  0.2f, 0.4f, 0.9f,
            -0.5f,  0.5f, -0.5f,  0.2f, 0.4f, 0.9f,
            -0.5f, -0.5f, -0.5f,  0.2f, 0.4f, 0.9f,
            -0.5f, -0.5f, -0.5f,  0.2f, 0.4f, 0.9f,
            -0.5f, -0.5f,  0.5f,  0.2f, 0.4f, 0.9f,
            -0.5f,  0.5f,  0.5f,  0.2f, 0.4f, 0.9f,

            // Правая грань (желтая)
             0.5f,  0.5f,  0.5f,  0.9f, 0.8f, 0.2f,
             0.5f,  0.5f, -0.5f,  0.9f, 0.8f, 0.2f,
             0.5f, -0.5f, -0.5f,  0.9f, 0.8f, 0.2f,
             0.5f, -0.5f, -0.5f,  0.9f, 0.8f, 0.2f,
             0.5f, -0.5f,  0.5f,  0.9f, 0.8f, 0.2f,
             0.5f,  0.5f,  0.5f,  0.9f, 0.8f, 0.2f,

            // Нижняя грань (фиолетовая)
            -0.5f, -0.5f, -0.5f,  0.7f, 0.2f, 0.8f,
             0.5f, -0.5f, -0.5f,  0.7f, 0.2f, 0.8f,
             0.5f, -0.5f,  0.5f,  0.7f, 0.2f, 0.8f,
             0.5f, -0.5f,  0.5f,  0.7f, 0.2f, 0.8f,
            -0.5f, -0.5f,  0.5f,  0.7f, 0.2f, 0.8f,
            -0.5f, -0.5f, -0.5f,  0.7f, 0.2f, 0.8f,

            // Верхняя грань (бирюзовая)
            -0.5f,  0.5f, -0.5f,  0.2f, 0.8f, 0.8f,
             0.5f,  0.5f, -0.5f,  0.2f, 0.8f, 0.8f,
             0.5f,  0.5f,  0.5f,  0.2f, 0.8f, 0.8f,
             0.5f,  0.5f,  0.5f,  0.2f, 0.8f, 0.8f,
            -0.5f,  0.5f,  0.5f,  0.2f, 0.8f, 0.8f,
            -0.5f,  0.5f, -0.5f,  0.2f, 0.8f, 0.8f
        };

        unsigned int VBO, VAO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // Атрибут 0: координаты (3 float, шаг 6 float)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        // Атрибут 1: цвет (3 float, смещение 3 float от начала вершины)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        // Главный цикл
        while (!window.shouldClose()) {
            window.pollEvents();
            Input::update();

            if (Input::isKeyDown(Key::Escape))
                window.close();

            // Очищаем и экран, и буфер глубины
            glClearColor(0.1f, 0.12f, 0.15f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            cubeShader.use();

            // 1. Матрица модели (вращаем куб со временем)
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::rotate(model, window.getTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

            // 2. Матрица вида (отодвигаем камеру на 3 единицы назад по оси Z)
            glm::mat4 view = glm::mat4(1.0f);
            view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));

            // 3. Матрица проекции (угол обзора 45 градусов, соотношение сторон 1280/720)
            glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 100.0f);

            // Передаем матрицы в шейдер
            cubeShader.setMat4("model", model);
            cubeShader.setMat4("view", view);
            cubeShader.setMat4("projection", projection);

            // Рисуем все 36 вершин куба
            glBindVertexArray(VAO);
            glDrawArrays(GL_TRIANGLES, 0, 36);

            window.swapBuffers();
        }

        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
    }

    return 0;
}
