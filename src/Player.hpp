#pragma once

#include <glm/glm.hpp>

class World;
class Camera;

// Player physics body: position/velocity, WASD+Space+Shift movement,
// gravity, and basic AABB-vs-voxel collision resolved per axis.
class Player {
public:
    explicit Player(glm::vec3 spawnPosition);

    // moveDir is a normalized-ish (forward, right) intent in camera space;
    // camera provides front/right vectors so movement follows look direction.
    void update(float dt, World& world, const Camera& camera,
                bool forward, bool backward, bool left, bool right,
                bool jump, bool sneak);

    glm::vec3 eyePosition() const;

    const glm::vec3& position() const { return position_; }
    void setPosition(const glm::vec3& pos) { position_ = pos; }

    static constexpr float kHalfWidth = 0.3f;
    static constexpr float kHeight = 1.8f;
    static constexpr float kEyeOffset = 1.6f;

private:
    void moveAxis(World& world, float& posComponent, float delta, int axis);
    bool collidesAt(World& world, const glm::vec3& pos) const;

    glm::vec3 position_;
    glm::vec3 velocity_{0.0f};
    bool onGround_ = false;

    float walkSpeed_ = 4.5f;
    float sneakSpeed_ = 2.0f;
    float jumpSpeed_ = 7.5f;
    float gravity_ = 20.0f;
};
