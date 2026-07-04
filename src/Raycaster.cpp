#include "Raycaster.hpp"
#include "World.hpp"

#include <cmath>
#include <limits>

namespace {
int stepSign(float v) { return v > 0.0f ? 1 : (v < 0.0f ? -1 : 0); }
}

std::optional<RaycastHit> Raycaster::raycast(const World& world, const glm::vec3& origin,
                                              const glm::vec3& direction, float maxDistance) {
    glm::vec3 dir = direction;
    if (glm::length(dir) < 1e-8f) {
        return std::nullopt;
    }
    dir = glm::normalize(dir);

    glm::ivec3 voxel(static_cast<int>(std::floor(origin.x)),
                      static_cast<int>(std::floor(origin.y)),
                      static_cast<int>(std::floor(origin.z)));

    const int stepX = stepSign(dir.x);
    const int stepY = stepSign(dir.y);
    const int stepZ = stepSign(dir.z);

    // Distance along the ray to cross one full voxel in each axis.
    const float tDeltaX = (dir.x != 0.0f) ? std::abs(1.0f / dir.x) : std::numeric_limits<float>::infinity();
    const float tDeltaY = (dir.y != 0.0f) ? std::abs(1.0f / dir.y) : std::numeric_limits<float>::infinity();
    const float tDeltaZ = (dir.z != 0.0f) ? std::abs(1.0f / dir.z) : std::numeric_limits<float>::infinity();

    auto initialT = [](float originComp, int voxelComp, int step, float dirComp) -> float {
        if (step == 0) return std::numeric_limits<float>::infinity();
        const float boundary = (step > 0) ? (voxelComp + 1.0f) : static_cast<float>(voxelComp);
        return (boundary - originComp) / dirComp;
    };

    float tMaxX = initialT(origin.x, voxel.x, stepX, dir.x);
    float tMaxY = initialT(origin.y, voxel.y, stepY, dir.y);
    float tMaxZ = initialT(origin.z, voxel.z, stepZ, dir.z);

    glm::ivec3 lastStepAxis(0, 0, 0);
    float traveled = 0.0f;

    // Check the starting voxel first in case the origin is embedded in a block.
    while (traveled <= maxDistance) {
        if (world.isSolidAt(voxel.x, voxel.y, voxel.z)) {
            glm::ivec3 normal = -lastStepAxis;
            if (normal == glm::ivec3(0, 0, 0)) {
                // Origin started inside a solid block; report an upward normal as a fallback.
                normal = glm::ivec3(0, 1, 0);
            }
            RaycastHit hit;
            hit.blockPos = voxel;
            hit.normal = normal;
            return hit;
        }

        if (tMaxX < tMaxY && tMaxX < tMaxZ) {
            voxel.x += stepX;
            traveled = tMaxX;
            tMaxX += tDeltaX;
            lastStepAxis = glm::ivec3(stepX, 0, 0);
        } else if (tMaxY < tMaxZ) {
            voxel.y += stepY;
            traveled = tMaxY;
            tMaxY += tDeltaY;
            lastStepAxis = glm::ivec3(0, stepY, 0);
        } else {
            voxel.z += stepZ;
            traveled = tMaxZ;
            tMaxZ += tDeltaZ;
            lastStepAxis = glm::ivec3(0, 0, stepZ);
        }
    }

    return std::nullopt;
}
