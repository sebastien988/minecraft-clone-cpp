#pragma once

#include <unordered_map>
#include <memory>
#include <vector>
#include <cstdint>
#include <glm/glm.hpp>

#include "Common.hpp"
#include "Chunk.hpp"
#include "TerrainGenerator.hpp"

class TextureAtlas;

// Owns all loaded chunks, keyed by packed (cx,cz). Handles streaming
// (load/unload by render distance), dirty-mesh rebuilding, and provides
// world-space block access used by meshing, physics, and raycasting.
class World {
public:
    explicit World(int seed, int renderDistanceChunks = DEFAULT_RENDER_DISTANCE_CHUNKS);

    static void worldToChunk(int worldX, int worldZ, int& cx, int& cz);
    static void worldToLocal(int worldX, int worldZ, int& lx, int& lz);

    BlockId getBlock(int worldX, int worldY, int worldZ) const;
    void setBlock(int worldX, int worldY, int worldZ, BlockId id);

    Chunk* getChunk(int cx, int cz);
    const Chunk* getChunk(int cx, int cz) const;

    void markChunkDirty(int cx, int cz);

    // Streams chunks around playerPos, rebuilds a bounded number of dirty
    // meshes this frame (using atlas for UVs), and unloads chunks outside
    // render distance.
    void update(const glm::vec3& playerPos, const TextureAtlas& atlas);

    int renderDistanceChunks() const { return renderDistanceChunks_; }

    const std::unordered_map<ChunkKey, std::unique_ptr<Chunk>>& chunks() const { return chunks_; }

    bool isSolidAt(int worldX, int worldY, int worldZ) const;

private:
    Chunk& loadOrCreateChunk(int cx, int cz);
    void rebuildMesh(Chunk& chunk, const TextureAtlas& atlas);

    std::unordered_map<ChunkKey, std::unique_ptr<Chunk>> chunks_;
    TerrainGenerator terrain_;
    int renderDistanceChunks_;
    int lastPlayerChunkX_ = INT32_MIN;
    int lastPlayerChunkZ_ = INT32_MIN;
};
