#include "TextureAtlas.hpp"

#include <glad/glad.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <stdexcept>

TextureAtlas::TextureAtlas(const std::string& path, int tileSizePx, int gridSize)
    : tileSizePx_(tileSizePx), gridSize_(gridSize) {
    stbi_set_flip_vertically_on_load(true);

    int channels = 0;
    unsigned char* data = stbi_load(path.c_str(), &atlasWidth_, &atlasHeight_, &channels, 4);
    if (!data) {
        throw std::runtime_error("Failed to load texture atlas: " + path);
    }

    glGenTextures(1, &textureId_);
    glBindTexture(GL_TEXTURE_2D, textureId_);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, atlasWidth_, atlasHeight_, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
}

TextureAtlas::~TextureAtlas() {
    if (textureId_ != 0) {
        glDeleteTextures(1, &textureId_);
    }
}

void TextureAtlas::bind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, textureId_);
}

glm::vec4 TextureAtlas::uvRect(int tileIndex) const {
    const int col = tileIndex % gridSize_;
    const int row = tileIndex / gridSize_;
    const float tileUv = 1.0f / static_cast<float>(gridSize_);

    const float u0 = col * tileUv;
    const float u1 = u0 + tileUv;
    // Texture was loaded with vertical flip, so row 0 (top of atlas image)
    // ends up at v-high in flipped texture space.
    const float v1 = 1.0f - row * tileUv;
    const float v0 = v1 - tileUv;

    return glm::vec4(u0, v0, u1, v1);
}
