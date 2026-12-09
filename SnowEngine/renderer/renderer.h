#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

#include "meshGPU.h"

class Renderer {

public:

    bool init();
    void terminate();

    void clear();
    void render();

    void toggleBlending(const bool state);
    void toggleDepthTest(const bool state);
    void toggleCulling(const bool state);

    void toggleTriangleFill(const bool state);

    void resetBlending();
    void resetDepth();
    void resetCulling();

    void resetTriangleFill();

    void invertCullFace() {}

    void startFrame();
    void endFrame(GLFWwindow* window);

    void setViewport(unsigned int width, unsigned int height) const;

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//

    void drawMesh(const MeshGPU& mesh, const glm::mat4& model);

private:

    bool currBlendState;
    bool lastBlendState;

    bool currDepthState;
    bool lastDepthState;

    bool currCullState;
    bool lastCullState;

    bool currTriangleFillState;
    bool lastTriangleFillState;
};