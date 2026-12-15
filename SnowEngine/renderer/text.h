#pragma once

#include <map>
#include <string>
#include <unordered_map>

#include <glm/glm.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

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
    ~Font();

    Font(const Font&) = delete;
    Font& operator=(const Font&) = delete;

    Font(Font&& other) noexcept {

        VAO = other.VAO;
        VBO = other.VBO;

        font = other.font;
        Characters = other.Characters;
    }

    Font& operator=(Font&& other) noexcept {

        if (this != &other) {

            this->destroy();
            
            VAO = other.VAO;
            VBO = other.VBO;
            
            font = other.font;
            Characters = other.Characters;
        }

        return *this;
    }

    void bindVAO();
    void bindVBO();

    std::map <char, TextCharacter> getCharacters() const { return Characters; }

private:

    GLuint VAO = 0U;
    GLuint VBO = 0U;

    FT_Face font;
    std::map <char, TextCharacter> Characters;

    void destroy();
};

class TextManager {

public:

    TextManager();
    ~TextManager();    

    void addFont(const std::string& path);

    void renderText(
        std::string& text,
        std::string& font,
        glm::vec2 pos,
        float scale
    );

private:
    
    FT_Library ft;
    std::unordered_map <std::string, Font> loadedFonts;

    void destroy();
};