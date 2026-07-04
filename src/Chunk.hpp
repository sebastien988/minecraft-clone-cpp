#pragma once

#include <vector>
#include <functional>
#include <memory>
#include "Common.hpp"
#include "Block.hpp"

class ChunkMesh;

// A single 16x128x16 column of blocks. Coordinates (x,y,z) are chunk-local:
// x,z in [0, CHUNK_SIZE_X/Z), y in [0, CHUNK_SIZE_Y).
class Chunk {
public:
    // Invoked when a block write on this chunk's border potentially affects
    // an adjacent chunk's mesh (e.g. neighbor face culling changes).
    using DirtyNeighborCallback = std::function<void(int cx, int cz)>;

    Chunk(int cx, int cz);
    ~Chunk(); // defined in Chunk.cpp where ChunkMesh is a complete type

    // Move-only: declared here, defined in Chunk.cpp where ChunkMesh is
    // complete, since the implicit versions would need ChunkMesh's size.
    Chunk(Chunk&&) noexcept;
    Chunk& operator=(Chunk&&) noexcept;
    Chunk(const Chunk&) = delete;
    Chunk& operator=(const Chunk&) = delete;

    int chunkX() const { return cx_; }
    int chunkZ() const { return cz_; }

    BlockId getBlock(int x, int y, int z) const;
    void setBlock(int x, int y, int z, BlockId id);

    bool isDirty() const { return dirty_; }
    void markDirty() { dirty_ = true; }
    void clearDirty() { dirty_ = false; }

    static bool inBounds(int x, int y, int z);

    const std::vector<uint8_t>& blocks() const { return blocks_; }

    void setDirtyNeighborCallback(DirtyNeighborCallback cb) { neighborCallback_ = std::move(cb); }

    ChunkMesh* mesh() { return mesh_.get(); }
    // Defined in Chunk.cpp where ChunkMesh is a complete type.
    void setMesh(std::unique_ptr<ChunkMesh> mesh);

private:
    static size_t index(int x, int y, int z);

    int cx_;
    int cz_;
    std::vector<uint8_t> blocks_;
    bool dirty_ = true;
    DirtyNeighborCallback neighborCallback_;
    std::unique_ptr<ChunkMesh> mesh_;
};
