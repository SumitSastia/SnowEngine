#include "textureManager.h"

#include "utils/assert.h"
#include "utils/logger.h"
#include "utils/stringUtils.h"

#include "SnowEngine/core/timer.h"
#include "SnowEngine/core/config.h"

const TextureHandle TextureManager::getTexID() {

    SNOW_ASSERT (
        lastFreeTexture < MAX_TEXTURES,
        "MAX_TEXTURES ALLOCATION REACHED!"
    )

    return lastFreeTexture++;
}

// TextureHandle TextureManager::load(const uint32_t hexColor) {
    
//     // CHECKING IF THE COLOR ALREADY EXISTS
//     auto it = colorLookUp.find(hexColor);

//     if (it != colorLookUp.end()) {
//         return it->second;
//     }

//     // NEW COLOR TEXTURE
//     const TextureHandle handle = this->getTexID();

//     // DEBUG: Tracks the time taken to load the Texture
//     Timer::getGlobal().startInterval();

//     loadedTextures.try_emplace(handle);
//     Texture& newTexture = loadedTextures.at(handle);

//     newTexture.load(hexColor);
//     newTexture.compile(gfx::RGBA, false);

//     // DEBUG: Append the initData into the vector
//     initData.push_back({
//         std::to_string(hexColor),
//         handle,
//         Timer::getGlobal().endInterval()
//     });

//     colorLookUp.insert({ hexColor, handle });

//     return handle;
// }

TextureHandle TextureManager::load(const std::string& path, const bool isRGB) {

    const std::string index = getFileName(path);

    // CHECKING IF THE TEXTURE ALREADY EXISTS
    auto it = textureLookUp.find(index);

    if (it != textureLookUp.end()) {
        return it->second;
    }

    // NEW IMAGE TEXTURE
    const TextureHandle handle = this->getTexID();

    // DEBUG: Tracks the time taken to load the Texture
    Timer::getGlobal().startInterval();
    
    loadedTextures.try_emplace(handle);
    Texture& newTexture = loadedTextures.at(handle);

    newTexture.load(directoryPath + path);
    newTexture.compile(isRGB? gfx::RGBA : gfx::SRGBA);

    // DEBUG: Append the initData into the vector
    initData.push_back({
        index,
        handle,
        Timer::getGlobal().endInterval()
    });

    textureLookUp.insert({ index, handle });

    return handle;
}

const Texture& TextureManager::get(const TextureHandle handle) const {

    auto it = loadedTextures.find(handle);

    if (it == loadedTextures.end()) {
        Logger::abort("Unknown shader with ID: '{}'", handle);
    }

    return loadedTextures.at(handle);
}

void TextureManager::printInitInfo() {

    for (const auto& data: initData) {
        Logger::info("Texture Loaded: {}, Handle: {}, InitTime: {}", data.name, data.handle, data.timeTaken);
    }
}