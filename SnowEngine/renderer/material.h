#pragma once

#include <cstdint>

// class Material {

// public:

//     void bind();

// private:

//     GLuint textureID;
// };

struct Material {

    uint32_t shaderID;

    void destroy() {};
};