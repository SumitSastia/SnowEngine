#pragma once

#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "SnowEngine/ecs/components/pointLight.h"

#define MAX_LIGHTS 16U

namespace core::buffers {

    struct PointLightRAW {

        glm::vec3 position;
        float constant;

        glm::vec3 color;
        float linear;

        glm::vec3 padding0;
        float quadratic;
    };
    
    struct PointLightData {

        PointLightRAW plights[MAX_LIGHTS];

        glm::vec3 padding1;
        uint32_t lightCount;
    };
}

class PointLightUBO {

public:

    void init();
    void update(const std::vector<core::buffers::PointLightRAW>& plights);
    
private:
    
    GLuint ubo;
    core::buffers::PointLightData buffer;
    
    void upload();
};