#pragma once

#include <memory>
#include "Common.hpp"
#include "Block.hpp"

class Chunk;
class FastNoiseLite;

// Generates heightmap-based terrain for a chunk using 2D OpenSimplex2 noise.
// Layers: stone below (height-4), dirt for the next few layers, grass on
// top, sand replacing grass/dirt near sea level, air above ground.
class TerrainGenerator {
public:
    explicit TerrainGenerator(int seed);
    ~TerrainGenerator();

    void generateChunk(Chunk& chunk) const;

    int heightAt(int worldX, int worldZ) const;

private:
    std::unique_ptr<FastNoiseLite> noise_;
};
