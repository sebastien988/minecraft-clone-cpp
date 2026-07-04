#include "Chunk.hpp"
#include "ChunkMesh.hpp"

Chunk::Chunk(int cx, int cz)
    : cx_(cx), cz_(cz), blocks_(CHUNK_BLOCK_COUNT, static_cast<uint8_t>(BlockId::Air)) {}

Chunk::~Chunk() = default;
Chunk::Chunk(Chunk&&) noexcept = default;
Chunk& Chunk::operator=(Chunk&&) noexcept = default;

void Chunk::setMesh(std::unique_ptr<ChunkMesh> mesh) {
    mesh_ = std::move(mesh);
}

bool Chunk::inBounds(int x, int y, int z) {
    return x >= 0 && x < CHUNK_SIZE_X &&
           y >= 0 && y < CHUNK_SIZE_Y &&
           z >= 0 && z < CHUNK_SIZE_Z;
}

size_t Chunk::index(int x, int y, int z) {
    // y-major layout: contiguous in x, then z, then y — arbitrary but consistent.
    return static_cast<size_t>(y) * (CHUNK_SIZE_X * CHUNK_SIZE_Z) +
           static_cast<size_t>(z) * CHUNK_SIZE_X +
           static_cast<size_t>(x);
}

BlockId Chunk::getBlock(int x, int y, int z) const {
    if (!inBounds(x, y, z)) {
        return BlockId::Air;
    }
    return static_cast<BlockId>(blocks_[index(x, y, z)]);
}

void Chunk::setBlock(int x, int y, int z, BlockId id) {
    if (!inBounds(x, y, z)) {
        return;
    }
    blocks_[index(x, y, z)] = static_cast<uint8_t>(id);
    dirty_ = true;

    if (!neighborCallback_) {
        return;
    }
    // Notify neighboring chunks if this write is on a chunk border, since
    // their meshes may need to cull/reveal a face across the boundary.
    if (x == 0) neighborCallback_(cx_ - 1, cz_);
    if (x == CHUNK_SIZE_X - 1) neighborCallback_(cx_ + 1, cz_);
    if (z == 0) neighborCallback_(cx_, cz_ - 1);
    if (z == CHUNK_SIZE_Z - 1) neighborCallback_(cx_, cz_ + 1);
}
