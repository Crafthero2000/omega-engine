#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <memory>

struct Vertex {
    glm::vec3 position;
    glm::vec3 color;
    glm::vec3 normal;
};

class Mesh {
    public:
        Mesh(const std::vector<Vertex>& vertices);
        ~Mesh();
        void draw() const;
        static std::unique_ptr<Mesh> createCube();

    private:
        unsigned int VBO = 0, VAO = 0;
        int vertexCount = 0;
};
