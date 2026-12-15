#include "pointLightBuffer.h"
#include "uniformBuffer.h"

void PointLightUBO::init() {

    buffer.lightCount = 0U;

    glGenBuffers(1, &ubo);
    glBindBuffer(GL_UNIFORM_BUFFER, ubo);

    glBufferData(
        GL_UNIFORM_BUFFER,
        sizeof(buffer),
        &buffer,
        GL_DYNAMIC_DRAW
    );

    glBindBufferBase(
        GL_UNIFORM_BUFFER,
        uboBindingPoint_PointLight,
        ubo
    );

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void PointLightUBO::update(const std::vector<core::buffers::PointLightRAW>& plights) {

    buffer.lightCount = plights.size();

    for (uint32_t i = 0; i < buffer.lightCount; i++) {
        buffer.plights[i] = plights[i];
    }
    
    this->upload();
}

void PointLightUBO::upload() {

    glBindBuffer(GL_UNIFORM_BUFFER, ubo);

    glBufferSubData(
        GL_UNIFORM_BUFFER,
        0,
        sizeof(buffer),
        &buffer
    );

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}