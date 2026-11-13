#include "renderer.h"

#include <glad/glad.h>

bool Renderer::init() {

    currBlendState = true;
    currDepthState = true;
    currCullState  = false;

    lastBlendState = currBlendState;
    lastDepthState = currDepthState;
    lastCullState  = currCullState;

    return true;
}

void Renderer::clear() {

    glClearColor(0.01f, 0.01f, 0.01f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::render() {

}

void Renderer::terminate() {

}

void Renderer::toggleBlending(const bool state) {

    lastBlendState = currBlendState;
    currBlendState = state;
    
    if (state) glEnable(GL_BLEND);
    else glDisable(GL_BLEND);
}

void Renderer::toggleDepthTest(const bool state) {

    lastDepthState = currDepthState;
    currDepthState = state;

    if (state) glEnable(GL_DEPTH_TEST);
    else glDisable(GL_DEPTH_TEST);
}

void Renderer::toggleCulling(const bool state) {

    lastCullState = currCullState;
    currCullState = state;

    if (state) glEnable(GL_CULL_FACE);
    else glDisable(GL_CULL_FACE);
}

void Renderer::resetBlending() {

    if (lastBlendState != currBlendState) {

        currBlendState = lastBlendState;
        toggleBlending(currBlendState);
    }
}

void Renderer::resetDepth() {

    if (lastDepthState != currDepthState) {

        currDepthState = lastDepthState;
        toggleDepthTest(currDepthState);
    }
}

void Renderer::resetCulling() {

    if (lastCullState != currCullState) {

        currCullState = lastCullState;
        toggleCulling(currCullState);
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