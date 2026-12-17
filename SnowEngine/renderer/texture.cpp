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

    pixelData = stbi_load(path.c_str(), &width, &height, &channels, 0);

    if (!pixelData) {
        Logger::abort("FAILED TO LOAD TEXTURE FILE!\n filePath: {}", path);
    }
}

void Texture::bind(const GLuint textureUnit) const {

    glActiveTexture(GL_TEXTURE0 + textureUnit);
    glBindTexture(GL_TEXTURE_2D, textureID);
}

void Texture::compile(const gfx::GL_INTERNAL_FORMATS format, bool generateMipMaps) {

    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    GLenum dataFormat;

    switch (channels) {

        case 1: dataFormat = GL_RED;  break;
        case 2: dataFormat = GL_RG;   break;
        case 3: dataFormat = GL_RGB;  break;
        case 4: dataFormat = GL_RGBA; break;

        default: Logger::abort("TEXTURE_COMPILATION_ERROR: UNSUPPORTED IMAGE-FORMAT");
    }

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        gfx::internalFormats[format],
        width,
        height,
        0,
        dataFormat,
        gfx::dataType[format],
        pixelData
    );

    if (generateMipMaps)
        glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(pixelData);

    pixelData = nullptr;
}

void Texture::destroy() {
    if (textureID) glDeleteTextures(1, &textureID);
}