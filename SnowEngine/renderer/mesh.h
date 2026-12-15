#pragma once

#include <vector>
#include <glm/glm.hpp>

struct Vertex2D {

    glm::vec2 position;
    glm::vec2 textureCords;

    Vertex2D(
        const glm::vec2 position     = glm::vec2(0.0f),
        const glm::vec2 textureCords = glm::vec2(0.0f)
    ):
        position(position),
        textureCords(textureCords) {
    }
};

struct Vertex3D {

    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 textureCords;

    Vertex3D(
        const glm::vec3& position     = glm::vec3(0.0f),
        const glm::vec3& normal       = glm::vec3(0.0f),
        const glm::vec2& textureCords = glm::vec3(0.0f)
    ):
        position(position),
        normal(normal),
        textureCords(textureCords) {
    }
};

struct Vertex3DNorm {

    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 tangent;
    glm::vec2 textureCords;

    Vertex3DNorm(
        const glm::vec3& position     = glm::vec3(0.0f),
        const glm::vec3& normal       = glm::vec3(0.0f),
        const glm::vec3& tangent      = glm::vec3(0.0f),
        const glm::vec2& textureCords = glm::vec2(0.0f)
    ):
        position(position),
        normal(normal),
        tangent(tangent),
        textureCords(textureCords) {
    }
};

struct Mesh2D {

    std::vector <Vertex2D> vertices;
    std::vector <uint32_t> indices;
};

struct Mesh3D {

    std::vector <Vertex3D> vertices;
    std::vector <uint32_t> indices;
};

struct Mesh3DNorm {

    std::vector <Vertex3DNorm> vertices;
    std::vector <uint32_t> indices;
};