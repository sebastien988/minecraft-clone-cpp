#include "TerrainGenerator.hpp"
#include "Chunk.hpp"

#include <FastNoiseLite.h>
#include <algorithm>

TerrainGenerator::TerrainGenerator(int seed) : noise_(std::make_unique<FastNoiseLite>(seed)) {
    noise_->SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    noise_->SetFrequency(0.01f);
    noise_->SetFractalType(FastNoiseLite::FractalType_FBm);
    noise_->SetFractalOctaves(4);
    noise_->SetFractalLacunarity(2.0f);
    noise_->SetFractalGain(0.5f);
}

TerrainGenerator::~TerrainGenerator() = default;

int TerrainGenerator::heightAt(int worldX, int worldZ) const {
    const float n = noise_->GetNoise(static_cast<float>(worldX), static_cast<float>(worldZ));
    // n is roughly in [-1, 1]; scale to a reasonable height variation.
    return BASE_TERRAIN_HEIGHT + static_cast<int>(n * 16.0f);
}

void TerrainGenerator::generateChunk(Chunk& chunk) const {
    const int cx = chunk.chunkX();
    const int cz = chunk.chunkZ();

    for (int lx = 0; lx < CHUNK_SIZE_X; ++lx) {
        for (int lz = 0; lz < CHUNK_SIZE_Z; ++lz) {
            const int worldX = cx * CHUNK_SIZE_X + lx;
            const int worldZ = cz * CHUNK_SIZE_Z + lz;
            const int height = heightAt(worldX, worldZ);
            const int clampedHeight = std::min(height, CHUNK_SIZE_Y - 1);

            for (int y = 0; y <= clampedHeight; ++y) {
                BlockId id;
                if (y < height - 4) {
                    id = BlockId::Stone;
                } else if (y < height) {
                    // Near sea level, replace surface dirt with sand banks.
                    id = (height <= SEA_LEVEL + 1) ? BlockId::Sand : BlockId::Dirt;
                } else {
                    // Top layer: sand at/near sea level, otherwise grass.
                    id = (height <= SEA_LEVEL + 1) ? BlockId::Sand : BlockId::Grass;
                }
                chunk.setBlock(lx, y, lz, id);
            }
        }
    }
    chunk.markDirty();
}
