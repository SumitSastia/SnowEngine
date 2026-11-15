#pragma once

#include <cstdint>
#include <glad/glad.h>

class MeshGPU {

public:

    void draw();

private:

    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    uint32_t indices;
};