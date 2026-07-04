#include "World.hpp"
#include "ChunkMesh.hpp"
#include "TextureAtlas.hpp"

#include <cmath>

World::World(int seed, int renderDistanceChunks)
    : terrain_(seed), renderDistanceChunks_(renderDistanceChunks) {}

void World::worldToChunk(int worldX, int worldZ, int& cx, int& cz) {
    cx = static_cast<int>(std::floor(static_cast<float>(worldX) / CHUNK_SIZE_X));
    cz = static_cast<int>(std::floor(static_cast<float>(worldZ) / CHUNK_SIZE_Z));
}

void World::worldToLocal(int worldX, int worldZ, int& lx, int& lz) {
    lx = worldX - static_cast<int>(std::floor(static_cast<float>(worldX) / CHUNK_SIZE_X)) * CHUNK_SIZE_X;
    lz = worldZ - static_cast<int>(std::floor(static_cast<float>(worldZ) / CHUNK_SIZE_Z)) * CHUNK_SIZE_Z;
}

Chunk* World::getChunk(int cx, int cz) {
    auto it = chunks_.find(packChunkKey(cx, cz));
    return it != chunks_.end() ? it->second.get() : nullptr;
}

const Chunk* World::getChunk(int cx, int cz) const {
    auto it = chunks_.find(packChunkKey(cx, cz));
    return it != chunks_.end() ? it->second.get() : nullptr;
}

BlockId World::getBlock(int worldX, int worldY, int worldZ) const {
    if (worldY < 0 || worldY >= CHUNK_SIZE_Y) {
        return BlockId::Air;
    }
    int cx, cz, lx, lz;
    worldToChunk(worldX, worldZ, cx, cz);
    worldToLocal(worldX, worldZ, lx, lz);
    const Chunk* chunk = getChunk(cx, cz);
    if (!chunk) {
        return BlockId::Air;
    }
    return chunk->getBlock(lx, worldY, lz);
}

bool World::isSolidAt(int worldX, int worldY, int worldZ) const {
    return getBlockInfo(getBlock(worldX, worldY, worldZ)).isSolid;
}

void World::setBlock(int worldX, int worldY, int worldZ, BlockId id) {
    if (worldY < 0 || worldY >= CHUNK_SIZE_Y) {
        return;
    }
    int cx, cz, lx, lz;
    worldToChunk(worldX, worldZ, cx, cz);
    worldToLocal(worldX, worldZ, lx, lz);
    Chunk& chunk = loadOrCreateChunk(cx, cz);
    chunk.setBlock(lx, worldY, lz, id);
}

void World::markChunkDirty(int cx, int cz) {
    if (Chunk* chunk = getChunk(cx, cz)) {
        chunk->markDirty();
    }
}

Chunk& World::loadOrCreateChunk(int cx, int cz) {
    const ChunkKey key = packChunkKey(cx, cz);
    auto it = chunks_.find(key);
    if (it != chunks_.end()) {
        return *it->second;
    }
    auto chunk = std::make_unique<Chunk>(cx, cz);
    chunk->setDirtyNeighborCallback([this](int ncx, int ncz) { markChunkDirty(ncx, ncz); });
    terrain_.generateChunk(*chunk);
    Chunk& ref = *chunk;
    chunks_.emplace(key, std::move(chunk));
    return ref;
}

void World::rebuildMesh(Chunk& chunk, const TextureAtlas& atlas) {
    if (!chunk.mesh()) {
        chunk.setMesh(std::make_unique<ChunkMesh>());
    }
    chunk.mesh()->rebuild(chunk, *this, atlas);
    chunk.clearDirty();
}

void World::update(const glm::vec3& playerPos, const TextureAtlas& atlas) {
    int playerChunkX, playerChunkZ;
    worldToChunk(static_cast<int>(std::floor(playerPos.x)), static_cast<int>(std::floor(playerPos.z)),
                 playerChunkX, playerChunkZ);

    // Stream in chunks within render distance (square radius, simple and fast).
    for (int dz = -renderDistanceChunks_; dz <= renderDistanceChunks_; ++dz) {
        for (int dx = -renderDistanceChunks_; dx <= renderDistanceChunks_; ++dx) {
            loadOrCreateChunk(playerChunkX + dx, playerChunkZ + dz);
        }
    }

    // Rebuild a bounded number of dirty meshes per frame to avoid stalls.
    int rebuildsThisFrame = 0;
    for (auto& [key, chunkPtr] : chunks_) {
        if (rebuildsThisFrame >= MAX_CHUNK_REBUILDS_PER_FRAME) break;
        if (chunkPtr->isDirty()) {
            rebuildMesh(*chunkPtr, atlas);
            ++rebuildsThisFrame;
        }
    }

    // Unload chunks well outside render distance to bound memory use.
    const int unloadRadius = renderDistanceChunks_ + 2;
    for (auto it = chunks_.begin(); it != chunks_.end();) {
        int cx, cz;
        unpackChunkKey(it->first, cx, cz);
        if (std::abs(cx - playerChunkX) > unloadRadius || std::abs(cz - playerChunkZ) > unloadRadius) {
            it = chunks_.erase(it);
        } else {
            ++it;
        }
    }

    lastPlayerChunkX_ = playerChunkX;
    lastPlayerChunkZ_ = playerChunkZ;
}
