#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

namespace core::buffers {

    struct CameraData {

        glm::mat4 projection;
        glm::mat4 view;
        glm::vec3 position;
        float    _padding_;
    };
}

class CameraUBO {

public:

    void init();
    void update();
    
private:
    
    GLuint ubo;
    core::buffers::CameraData buffer;
    
    void upload();
};