#pragma once

#include <string>
#include <glm/glm.hpp>

// Loads a PNG grid-atlas (default 4x4 tiles of 16x16 pixels) and provides
// UV rects per tile index for mesh generation, plus GL texture binding.
class TextureAtlas {
public:
    TextureAtlas(const std::string& path, int tileSizePx = 16, int gridSize = 4);
    ~TextureAtlas();

    TextureAtlas(const TextureAtlas&) = delete;
    TextureAtlas& operator=(const TextureAtlas&) = delete;

    void bind(unsigned int unit = 0) const;

    // Returns the {u0, v0, u1, v1} UV rect for a given tile index (row-major).
    glm::vec4 uvRect(int tileIndex) const;

    int gridSize() const { return gridSize_; }

private:
    unsigned int textureId_ = 0;
    int tileSizePx_;
    int gridSize_;
    int atlasWidth_ = 0;
    int atlasHeight_ = 0;
};
