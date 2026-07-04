#pragma once

#include <optional>
#include <glm/glm.hpp>

class World;

struct RaycastHit {
    glm::ivec3 blockPos;   // World-space integer coordinate of the hit block.
    glm::ivec3 normal;     // Face normal of the side that was hit (axis-aligned unit vector).
};

// Amanatides & Woo DDA voxel traversal: steps through the voxel grid along
// a ray, testing each visited voxel for solidity.
class Raycaster {
public:
    static std::optional<RaycastHit> raycast(const World& world, const glm::vec3& origin,
                                              const glm::vec3& direction, float maxDistance);
};
