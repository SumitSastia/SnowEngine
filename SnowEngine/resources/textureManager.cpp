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

TextureHandle TextureManager::load(const std::string& path, const gfx::GL_INTERNAL_FORMATS format) {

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
    newTexture.compile(format);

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