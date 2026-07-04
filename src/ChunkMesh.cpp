#include "ChunkMesh.hpp"

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "Chunk.hpp"
#include "World.hpp"
#include "TextureAtlas.hpp"
#include "Block.hpp"
#include "Common.hpp"

namespace {

// One entry per cube face: normal, the 4 corner offsets (in CCW winding
// when viewed from outside), and the (dx,dy,dz) offset to the neighbor
// block that this face is shared with.
struct FaceDef {
    glm::vec3 normal;
    glm::vec3 corners[4];
    int nx, ny, nz;
};

const FaceDef kFaces[6] = {
    // +X
    {{1, 0, 0}, {{1, 0, 0}, {1, 0, 1}, {1, 1, 1}, {1, 1, 0}}, 1, 0, 0},
    // -X
    {{-1, 0, 0}, {{0, 0, 1}, {0, 0, 0}, {0, 1, 0}, {0, 1, 1}}, -1, 0, 0},
    // +Y (top)
    {{0, 1, 0}, {{0, 1, 1}, {1, 1, 1}, {1, 1, 0}, {0, 1, 0}}, 0, 1, 0},
    // -Y (bottom)
    {{0, -1, 0}, {{0, 0, 0}, {1, 0, 0}, {1, 0, 1}, {0, 0, 1}}, 0, -1, 0},
    // +Z
    {{0, 0, 1}, {{1, 0, 1}, {0, 0, 1}, {0, 1, 1}, {1, 1, 1}}, 0, 0, 1},
    // -Z
    {{0, 0, -1}, {{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}}, 0, 0, -1},
};

BlockId neighborBlock(const Chunk& chunk, const World& world, int x, int y, int z) {
    if (Chunk::inBounds(x, y, z)) {
        return chunk.getBlock(x, y, z);
    }
    // Cross-chunk lookup: translate to world coordinates and query World.
    const int worldX = chunk.chunkX() * CHUNK_SIZE_X + x;
    const int worldZ = chunk.chunkZ() * CHUNK_SIZE_Z + z;
    if (y < 0 || y >= CHUNK_SIZE_Y) {
        return BlockId::Air;
    }
    return world.getBlock(worldX, y, worldZ);
}

int tileForFace(const BlockInfo& info, int faceIndex) {
    // faceIndex 2 = +Y (top), 3 = -Y (bottom), else side.
    if (faceIndex == 2) return info.tileTop;
    if (faceIndex == 3) return info.tileBottom;
    return info.tileSide;
}

} // namespace

ChunkMesh::ChunkMesh() {
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);
}

ChunkMesh::~ChunkMesh() {
    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &vbo_);
    glDeleteBuffers(1, &ebo_);
}

void ChunkMesh::rebuild(const Chunk& chunk, const World& world, const TextureAtlas& atlas) {
    std::vector<float> vertices;
    std::vector<uint32_t> indices;
    vertices.reserve(4096);
    indices.reserve(6144);

    const int baseX = chunk.chunkX() * CHUNK_SIZE_X;
    const int baseZ = chunk.chunkZ() * CHUNK_SIZE_Z;

    for (int y = 0; y < CHUNK_SIZE_Y; ++y) {
        for (int z = 0; z < CHUNK_SIZE_Z; ++z) {
            for (int x = 0; x < CHUNK_SIZE_X; ++x) {
                const BlockId id = chunk.getBlock(x, y, z);
                if (id == BlockId::Air) continue;
                const BlockInfo& info = getBlockInfo(id);

                for (int f = 0; f < 6; ++f) {
                    const FaceDef& face = kFaces[f];
                    const BlockId neighbor = neighborBlock(chunk, world, x + face.nx, y + face.ny, z + face.nz);
                    const BlockInfo& neighborInfo = getBlockInfo(neighbor);

                    // Emit the face if the neighbor is air/transparent (and
                    // not the same solid block type, to avoid leaf-on-leaf
                    // internal faces looking odd — simple check is enough here).
                    if (neighborInfo.isSolid && !neighborInfo.isTransparent) {
                        continue;
                    }
                    if (neighbor == id && info.isTransparent) {
                        continue;
                    }

                    const int tileIndex = tileForFace(info, f);
                    const glm::vec4 uv = atlas.uvRect(tileIndex);
                    const glm::vec2 faceUvs[4] = {
                        {uv.x, uv.y}, {uv.z, uv.y}, {uv.z, uv.w}, {uv.x, uv.w}
                    };

                    const uint32_t startIndex = static_cast<uint32_t>(vertices.size() / 9);
                    for (int c = 0; c < 4; ++c) {
                        const glm::vec3 pos = glm::vec3(baseX + x, y, baseZ + z) + face.corners[c];
                        vertices.push_back(pos.x);
                        vertices.push_back(pos.y);
                        vertices.push_back(pos.z);
                        vertices.push_back(face.normal.x);
                        vertices.push_back(face.normal.y);
                        vertices.push_back(face.normal.z);
                        vertices.push_back(faceUvs[c].x);
                        vertices.push_back(faceUvs[c].y);
                        vertices.push_back(static_cast<float>(tileIndex));
                    }
                    indices.push_back(startIndex + 0);
                    indices.push_back(startIndex + 1);
                    indices.push_back(startIndex + 2);
                    indices.push_back(startIndex + 0);
                    indices.push_back(startIndex + 2);
                    indices.push_back(startIndex + 3);
                }
            }
        }
    }

    uploadToGPU(vertices, indices);
}

void ChunkMesh::uploadToGPU(const std::vector<float>& vertices, const std::vector<uint32_t>& indices) {
    indexCount_ = indices.size();

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t), indices.data(), GL_STATIC_DRAW);

    const GLsizei stride = 9 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(8 * sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
}

void ChunkMesh::draw() const {
    if (indexCount_ == 0) return;
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount_), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}
