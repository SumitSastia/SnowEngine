#include "cameraBuffer.h"
#include "uniformBuffer.h"

#include "SnowEngine/core/camera.h"

void CameraUBO::init() {

    buffer.projection = Camera::getProjection();
    buffer.view       = Camera::getView();
    buffer.position   = Camera::getPosition();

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
        uboBindingPoint_Camera,
        ubo
    );

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void CameraUBO::update() {

    core::buffers::CameraData newBuffer {

        Camera::getProjection(),
        Camera::getView(),
        Camera::getPosition(),
        0.0f
    };

    if (
        buffer.projection != newBuffer.projection ||
        buffer.view       != newBuffer.view       ||
        buffer.position   != newBuffer.position
    ) {
        buffer = newBuffer;
        this->upload();
    }
}

#include "utils/logger.h"

void CameraUBO::upload() {

    glBindBuffer(GL_UNIFORM_BUFFER, ubo);

    glBufferSubData(
        GL_UNIFORM_BUFFER,
        0,
        sizeof(buffer),
        &buffer
    );

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}