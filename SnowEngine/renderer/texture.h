#pragma once

#include <string>
#include <glad/glad.h>

namespace gfx {

    enum GL_INTERNAL_FORMATS : uint16_t {

        SRGBA,
        RGBA32,
        RGBA16,
        RGBA,
        SRGB,
        RGB,
        RED
    };

    inline GLenum internalFormats[] = {

        GL_SRGB8_ALPHA8,
        GL_RGBA32F,
        GL_RGBA16F,
        GL_RGBA8,
        GL_SRGB8,
        GL_RGB8,
        GL_R8
    };

    inline GLenum dataType[] = {

        GL_UNSIGNED_BYTE,
        GL_FLOAT,
        GL_FLOAT,
        GL_UNSIGNED_BYTE,
        GL_UNSIGNED_BYTE,
        GL_UNSIGNED_BYTE,
        GL_UNSIGNED_BYTE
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

    void compile(const gfx::GL_INTERNAL_FORMATS format, bool generateMipMaps = true);

private:

    int width  = 0;
    int height = 0;
    int channels = 0;

    GLuint textureID = 0U;
    unsigned char* pixelData = nullptr;

    void destroy();
};