#pragma once

#include <vector>
#include <cstdint>
#include <cstddef>

class Chunk;
class World;
class TextureAtlas;

// Owns the GPU-side VAO/VBO/EBO for a single chunk's visible geometry.
// Vertex layout (9 floats): px,py,pz, nx,ny,nz, u,v, tileIndex.
class ChunkMesh {
public:
    ChunkMesh();
    ~ChunkMesh();

    ChunkMesh(const ChunkMesh&) = delete;
    ChunkMesh& operator=(const ChunkMesh&) = delete;

    // Rebuilds vertex/index data from chunk block data, culling faces whose
    // neighbor (possibly in an adjacent chunk via World) is solid & opaque.
    void rebuild(const Chunk& chunk, const World& world, const TextureAtlas& atlas);

    void draw() const;

    size_t indexCount() const { return indexCount_; }

private:
    void uploadToGPU(const std::vector<float>& vertices, const std::vector<uint32_t>& indices);

    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;
    unsigned int ebo_ = 0;
    size_t indexCount_ = 0;
};
