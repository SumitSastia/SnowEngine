#pragma once

#include <cstdint>
#include <glad/glad.h>

struct MeshGPU {

    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    uint32_t indicesCount;
    
    void draw() const;

    MeshGPU();
    ~MeshGPU();

    MeshGPU(const MeshGPU&) = delete;
    MeshGPU& operator=(const MeshGPU&) = delete;

    MeshGPU(MeshGPU&& other) noexcept {

        VAO = other.VAO;
        VBO = other.VBO;
        EBO = other.EBO;

        indicesCount = other.indicesCount;
    }

    MeshGPU& operator=(MeshGPU&& other) noexcept {

        if (this != &other) {

            glDeleteBuffers(1, &VBO);
            glDeleteBuffers(1, &EBO);
            glDeleteVertexArrays(1, &VAO);

            VAO = other.VAO;
            VBO = other.VBO;
            EBO = other.EBO;

            indicesCount = other.indicesCount;
        }

        return *this;
    }
};