#pragma once

#include <string>
#include <glad/glad.h>

namespace gfx {

    enum TextureInternalFormats : uint16_t {

        RGBA = GL_RGBA,
        SRGB = GL_SRGB,
        RGBA32F = GL_RGBA32F,
        SRGBA = GL_SRGB_ALPHA
    };
}

class Texture {

public:

    Texture();
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept {
        
        width  = other.width;
        height = other.height;

        textureID = other.textureID;
        pixelData = other.pixelData;
    }

    Texture& operator=(Texture&& other) noexcept {

        if (this != &other) {

            this->destroy();

            width  = other.width;
            height = other.height;

            textureID = other.textureID;
            pixelData = other.pixelData;
        }

        return *this;
    }

    // void load(const uint32_t hexColor);
    void load(const std::string& path);
    
    void bind(const GLuint textureUnit) const;

    void compile(const gfx::TextureInternalFormats format = gfx::RGBA, bool generateMipMaps = true);

private:

    int width  = 0;
    int height = 0;

    GLuint textureID = 0U;
    unsigned char* pixelData = nullptr;

    void destroy();
};