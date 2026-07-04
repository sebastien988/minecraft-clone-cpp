#pragma once

#include <cstdint>
#include <cstddef>

// Chunk dimensions. A chunk is a full-height column of blocks.
constexpr int CHUNK_SIZE_X = 16;
constexpr int CHUNK_SIZE_Y = 128;
constexpr int CHUNK_SIZE_Z = 16;
constexpr int CHUNK_BLOCK_COUNT = CHUNK_SIZE_X * CHUNK_SIZE_Y * CHUNK_SIZE_Z;

// World generation constants.
constexpr int SEA_LEVEL = 62;
constexpr int BASE_TERRAIN_HEIGHT = 64;

// Rendering / streaming constants.
constexpr int DEFAULT_RENDER_DISTANCE_CHUNKS = 8;
constexpr int MAX_CHUNK_REBUILDS_PER_FRAME = 4;

// Packs a chunk's (cx, cz) integer coordinates into a single 64-bit key
// for use in the chunk hash map. Coordinates are offset so negative
// values map to non-negative ranges before packing.
using ChunkKey = int64_t;

inline ChunkKey packChunkKey(int cx, int cz) {
    const uint64_t ux = static_cast<uint64_t>(static_cast<uint32_t>(cx));
    const uint64_t uz = static_cast<uint64_t>(static_cast<uint32_t>(cz));
    return static_cast<ChunkKey>((ux << 32) | uz);
}

inline void unpackChunkKey(ChunkKey key, int& cx, int& cz) {
    cx = static_cast<int>(static_cast<uint32_t>(static_cast<uint64_t>(key) >> 32));
    cz = static_cast<int>(static_cast<uint32_t>(static_cast<uint64_t>(key) & 0xFFFFFFFFu));
}
