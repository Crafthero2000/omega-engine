#include <cstddef>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <memory>
#include "mesh.h"

Mesh::Mesh(const std::vector<Vertex>& vertices) {
    vertexCount = vertices.size();
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertexCount * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(2);
}

Mesh::~Mesh() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Mesh::draw() const {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}

std::unique_ptr<Mesh> Mesh::createCube() {
    std::vector<Vertex> vertices = {
        // Задняя грань (красная)
        {{-0.5f, -0.5f, -0.5f}, {0.9f, 0.2f, 0.2f}, {0.0f, 0.0f, -1.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.9f, 0.2f, 0.2f}, {0.0f, 0.0f, -1.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.9f, 0.2f, 0.2f}, {0.0f, 0.0f, -1.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.9f, 0.2f, 0.2f}, {0.0f, 0.0f, -1.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.9f, 0.2f, 0.2f}, {0.0f, 0.0f, -1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.9f, 0.2f, 0.2f}, {0.0f, 0.0f, -1.0f}},

        // Передняя грань (зеленая)
        {{-0.5f, -0.5f,  0.5f}, {0.2f, 0.8f, 0.3f}, {0.0f, 0.0f, 1.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.2f, 0.8f, 0.3f}, {0.0f, 0.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.2f, 0.8f, 0.3f}, {0.0f, 0.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.2f, 0.8f, 0.3f}, {0.0f, 0.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.2f, 0.8f, 0.3f}, {0.0f, 0.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.2f, 0.8f, 0.3f}, {0.0f, 0.0f, 1.0f}},

        // Левая грань (синяя)
        {{-0.5f,  0.5f,  0.5f}, {0.2f, 0.4f, 0.9f}, {-1.0f, 0.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.2f, 0.4f, 0.9f}, {-1.0f, 0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.2f, 0.4f, 0.9f}, {-1.0f, 0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.2f, 0.4f, 0.9f}, {-1.0f, 0.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.2f, 0.4f, 0.9f}, {-1.0f, 0.0f, 0.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.2f, 0.4f, 0.9f}, {-1.0f, 0.0f, 0.0f}},

        // Правая грань (желтая)
        {{ 0.5f,  0.5f,  0.5f}, {0.9f, 0.8f, 0.2f}, {1.0f, 0.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.9f, 0.8f, 0.2f}, {1.0f, 0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.9f, 0.8f, 0.2f}, {1.0f, 0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.9f, 0.8f, 0.2f}, {1.0f, 0.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.9f, 0.8f, 0.2f}, {1.0f, 0.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.9f, 0.8f, 0.2f}, {1.0f, 0.0f, 0.0f}},

        // Нижняя грань (фиолетовая)
        {{-0.5f, -0.5f, -0.5f}, {0.7f, 0.2f, 0.8f}, {0.0f, -1.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.7f, 0.2f, 0.8f}, {0.0f, -1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.7f, 0.2f, 0.8f}, {0.0f, -1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.7f, 0.2f, 0.8f}, {0.0f, -1.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.7f, 0.2f, 0.8f}, {0.0f, -1.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.7f, 0.2f, 0.8f}, {0.0f, -1.0f, 0.0f}},

        // Верхняя грань (бирюзовая)
        {{-0.5f,  0.5f, -0.5f}, {0.2f, 0.8f, 0.8f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.2f, 0.8f, 0.8f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.2f, 0.8f, 0.8f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.2f, 0.8f, 0.8f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.2f, 0.8f, 0.8f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.2f, 0.8f, 0.8f}, {0.0f, 1.0f, 0.0f}}
    };
    return std::make_unique<Mesh>(vertices);
}
