#include "texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "utils/logger.h"

Texture::Texture() {
    glGenTextures(1, &textureID);
}

Texture::~Texture() {
    this->destroy();
}

// void Texture::load(const uint32_t hexColor) {

//     width  = 1;
//     height = 1;

//     pixelData = new unsigned char[4];

//     pixelData[0] = (hexColor >> 24) & 0xFF;
//     pixelData[1] = (hexColor >> 16) & 0xFF;
//     pixelData[2] = (hexColor >> 8)  & 0xFF;
//     pixelData[3] = hexColor & 0xFF;
// }

void Texture::load(const std::string& path) {

    pixelData = stbi_load(path.c_str(), &width, &height, nullptr, 4);

    if (!pixelData) {
        Logger::abort("FAILED TO LOAD TEXTURE FILE!\n filePath: {}", path);
    }
}

void Texture::bind(const GLuint textureUnit) const {

    glActiveTexture(GL_TEXTURE0 + textureUnit);
    glBindTexture(GL_TEXTURE_2D, textureID);
}

void Texture::compile(const gfx::TextureInternalFormats format, bool generateMipMaps) {

    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        pixelData
    );

    if (generateMipMaps)
        glGenerateMipmap(GL_TEXTURE_2D);

    if (width > 1 && height > 1)
        stbi_image_free(pixelData);
    else
        delete pixelData;

    pixelData = nullptr;
}

void Texture::destroy() {
    if (textureID) glDeleteTextures(1, &textureID);
}