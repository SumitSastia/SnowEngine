#pragma once

#include <map>
#include <string>
#include <unordered_map>

#include <glm/glm.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

#include "renderer.h"

typedef unsigned int GLuint;

struct TextCharacter {

    glm::ivec2 size;
    glm::ivec2 bearing;

    unsigned int textureID;
    unsigned int advance;
};

class Font {

public:

    Font(FT_Library ft, const std::string path);

    void bindVAO();
    void bindVBO();
    void destroy();

    std::map <char, TextCharacter> getCharacters() const { return Characters; }

private:

    FT_Face font;

    std::map <char, TextCharacter> Characters;
    glm::mat4 projection;

    GLuint VAO, VBO;
};

class TextManager {

public:

    static bool init();
    static void addFont(const std::string path);

    static void renderText(
        Renderer&   renderer,
        std::string text,
        std::string font,
        glm::vec3   color,
        glm::vec2   pos,
        float       scale
    );

    static void terminate();

private:

    static FT_Library ft;
    static std::unordered_map <std::string, Font> loadedFonts;
};