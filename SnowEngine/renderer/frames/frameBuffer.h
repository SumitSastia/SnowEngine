#pragma once

#include <glad/glad.h>
#include "SnowEngine/core/window.h"

namespace gfx {

    namespace internal {

        class Screen {
	
        public:
            static void bindVAO();

        private:

            GLuint vbo, vao;
            Screen();
        };
    }

    void renderScreenQuad();
}

class FrameBuffer {

public:

    FrameBuffer();
    ~FrameBuffer();

    uint16_t getWidth()  const { return width; }
	uint16_t getHeight() const { return height; }

    void bind() const;

protected:

    GLuint fbo = 0U;

    uint16_t width  = 0U;
    uint16_t height = 0U;
};

class DefaultFrameBuffer : public FrameBuffer {

public:

    DefaultFrameBuffer(
        const uint16_t width  = WINDOW_W,
        const uint16_t height = WINDOW_H
    );

    ~DefaultFrameBuffer();

    void bindColorTexture(const GLuint textureUnit) const;
    void bindDepthTexture(const GLuint textureUnit) const;

private:

    GLuint colorTexture = 0U;
    GLuint depthTexture = 0U;
};