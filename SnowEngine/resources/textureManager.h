#pragma once

#include <vector>
#include <cstdint>
#include <unordered_map>

#include "SnowEngine/renderer/texture.h"

#define MAX_TEXTURES 512U

typedef uint32_t TextureHandle;

class TextureManager {

public:

    // TextureHandle load(const uint32_t hexColor);
    TextureHandle load(const std::string& path, const gfx::GL_INTERNAL_FORMATS format);

    const Texture& get(const TextureHandle handle) const;

    // DEBUG
    void printInitInfo();

private:

    struct TextureInitData {

        std::string   name;
        TextureHandle handle;
        int64_t       timeTaken;

        TextureInitData(
            const std::string& name,
            const TextureHandle handle,
            const int64_t timeTaken
        ):
            name(name),
            handle(handle),
            timeTaken(timeTaken) {
        }
    };

    TextureHandle lastFreeTexture = 1U;

    std::vector <TextureInitData> initData;

    std::unordered_map <TextureHandle, Texture> loadedTextures;
    std::unordered_map <std::string, TextureHandle> textureLookUp;

    // std::unordered_map <uint32_t, TextureHandle> colorLookUp;

    const TextureHandle getTexID();
};