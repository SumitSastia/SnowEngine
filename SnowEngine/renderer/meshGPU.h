#pragma once

#include <cstdint>
#include <glad/glad.h>

struct MeshGPU {

    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    uint32_t indicesCount;
    
    void draw() const;
    void destroy();
};