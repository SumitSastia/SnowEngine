#include "renderer.h"

#include <glad/glad.h>

#include "utils/logger.h"

Renderer::Renderer() {

    currBlendState = false;
    currDepthState = false;
    currCullState  = false;

    currTriangleFillState = true;

    lastBlendState = currBlendState;
    lastDepthState = currDepthState;
    lastCullState  = currCullState;

    lastTriangleFillState = currTriangleFillState;

    this->toggleBlending(true);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    this->toggleDepthTest(true);
    // glDepthFunc();

    Logger::info("BLENDING:         {}", currBlendState? "ENABLED" : "DISABLED");
    Logger::info("DEPTH_TEST:       {}", currDepthState? "ENABLED" : "DISABLED");
    Logger::info("BACKFACE_CULLING: {}", currCullState?  "ENABLED" : "DISABLED");
}

void Renderer::clear() {

    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::clear(const glm::vec3& color) {

    glClearColor(color.r, color.g, color.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::bindDefaultFrameBuffer() const {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Renderer::toggleBlending(const bool state) {

    if (state != currBlendState) {

        lastBlendState = currBlendState;
        currBlendState = state;

        if (state) glEnable(GL_BLEND);
        else glDisable(GL_BLEND);
    }
}

void Renderer::toggleDepthTest(const bool state) {

    if (state != currDepthState) {

        lastDepthState = currDepthState;
        currDepthState = state;

        if (state) glEnable(GL_DEPTH_TEST);
        else glDisable(GL_DEPTH_TEST);
    }
}

void Renderer::toggleCulling(const bool state) {

    if (state != currCullState) {
    
        lastCullState = currCullState;
        currCullState = state;
    
        if (state) glEnable(GL_CULL_FACE);
        else glDisable(GL_CULL_FACE);
    }
}

void Renderer::toggleTriangleFill(const bool state) {

    if (state != currTriangleFillState) {

        lastTriangleFillState = currTriangleFillState;
        currTriangleFillState = state;

        if (state) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        else glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
}

void Renderer::resetBlending() {

    if (lastBlendState != currBlendState) {
        toggleBlending(lastBlendState);
    }
}

void Renderer::resetDepth() {

    if (lastDepthState != currDepthState) {
        toggleDepthTest(lastDepthState);
    }
}

void Renderer::resetCulling() {

    if (lastCullState != currCullState) {
        toggleCulling(lastCullState);
    }
}

void Renderer::resetTriangleFill() {

    if (lastTriangleFillState != currTriangleFillState) {
        toggleTriangleFill(lastTriangleFillState);
    }
}

void Renderer::startFrame() {
    this->clear();
}

void Renderer::endFrame(GLFWwindow* window) {
    glfwSwapBuffers(window);
}

void Renderer::setViewport(unsigned int width, unsigned int height) const {
    glViewport(0, 0, width, height);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//

void Renderer::drawMesh(const MeshGPU& mesh, const glm::mat4& model) {

    mesh.draw();
}