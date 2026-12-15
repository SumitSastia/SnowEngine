#include "text.h"

#include <vector>
#include <utility>

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include "utils/logger.h"
#include "utils/stringUtils.h"

#include "SnowEngine/core/window.h"
#include "SnowEngine/resources/shaderManager.h"

std::vector <std::string> defaultFonts = {
    "Lato-Bold.ttf"
};

// --------------------------------------------------------------------------------------------- //

Font::Font(FT_Library ft, const std::string path) {

    if (FT_New_Face(ft, path.c_str(), 0, &font)) {

        Logger::abort("Failed to load font file: {}", path);
    }

    FT_Set_Pixel_Sizes(font, 0, 48);

    glActiveTexture(GL_TEXTURE0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // disable byte-alignment restriction

    for (unsigned char c = 0; c < 128; c++) {

        // load character glyph 
        if (FT_Load_Char(font, c, FT_LOAD_RENDER))
        {
            Logger::error("FREETYTPE: Failed to load Glyph");
            continue;
        }

        // generate texture
        GLuint textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            font->glyph->bitmap.width,
            font->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            font->glyph->bitmap.buffer
        );

        // set texture options
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // now store character for later use
        TextCharacter character = {

            glm::ivec2(font->glyph->bitmap.width, font->glyph->bitmap.rows),
            glm::ivec2(font->glyph->bitmap_left, font->glyph->bitmap_top),
            textureID, 
            static_cast<unsigned int>(font->glyph->advance.x)
        };

        Characters.insert(std::pair<char, TextCharacter>(c, character));
    }

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);
    
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Font::bindVAO() {
    glBindVertexArray(VAO);
}

void Font::bindVBO() {
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
}

void Font::destroy() {

    if (VAO) glDeleteBuffers(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);

    if (font) {
        FT_Done_Face(font);
    }
}

Font::~Font() {
    this->destroy();
}

// --------------------------------------------------------------------------------------------- //

TextManager::TextManager() {

    if (FT_Init_FreeType(&ft)) {
        Logger::error("Failed to initialize FreeType Library!");
    }

    for (const auto& font: defaultFonts) {

        TextManager::addFont(
            "../assets/fonts/" + font
        );
    }
}

void TextManager::addFont(const std::string& path) {
    
    loadedFonts.try_emplace(getFileName(path), ft, path);
}

void TextManager::renderText(
    std::string& text,
    std::string& font,
    glm::vec2 pos,
    float scale
) {
    if (!loadedFonts.contains(font)) {
        Logger::abort("UNKNOWN FONT: {}", font);
    }

    Font& selectedFont = loadedFonts.at(font);

    selectedFont.bindVAO();
    glActiveTexture(GL_TEXTURE0);

    std::string::const_iterator c;

    auto Characters = selectedFont.getCharacters();

    for (c = text.begin(); c != text.end(); c++) {

        TextCharacter ch = Characters[*c];

        float xpos = pos.x + ch.bearing.x * scale;
        float ypos = pos.y - (ch.size.y - ch.bearing.y) * scale;

        float w = ch.size.x * scale;
        float h = ch.size.y * scale;

        float vertices[6][4] = {

            { xpos,   ypos+h, 0.0f, 0.0f },
            { xpos,   ypos,   0.0f, 1.0f },
            { xpos+w, ypos,   1.0f, 1.0f },

            { xpos,   ypos+h, 0.0f, 0.0f },
            { xpos+w, ypos,   1.0f, 1.0f },
            { xpos+w, ypos+h, 1.0f, 0.0f }
        };

        glBindTexture(GL_TEXTURE_2D, ch.textureID);

        selectedFont.bindVBO();
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glDrawArrays(GL_TRIANGLES, 0, 6);
        pos.x += (ch.advance >> 6) * scale;
    }

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void TextManager::destroy() {

    loadedFonts.clear();

    if (ft) {
        FT_Done_FreeType(ft);
        ft = nullptr;
    }
}

TextManager::~TextManager() {
    this->destroy();
}