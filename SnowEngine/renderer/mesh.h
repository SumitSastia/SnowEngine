#pragma once

#include <vector>
#include <glm/glm.hpp>

struct Vertex {

    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 textureCords;

    Vertex(
        const glm::vec3& position     = glm::vec3(0.0f),
        const glm::vec3& normal       = glm::vec3(0.0f),
        const glm::vec2& textureCords = glm::vec3(0.0f)
    ) :
        position(position),
        normal(normal),
        textureCords(textureCords) {
    }
};

struct Vertex_n {

    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 bitangent;
    glm::vec2 textureCords;

    Vertex_n(
        const glm::vec3& position     = glm::vec3(0.0f),
        const glm::vec3& normal       = glm::vec3(0.0f),
        const glm::vec3& bitangent    = glm::vec3(0.0f),
        const glm::vec2& textureCords = glm::vec3(0.0f)
    ) :
        position(position),
        normal(normal),
        bitangent(bitangent),
        textureCords(textureCords) {
    }
};

struct Mesh {

    std::vector <Vertex> vertices;
    std::vector <uint32_t> indices;
};