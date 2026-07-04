#include "Player.hpp"
#include "World.hpp"
#include "Camera.hpp"

#include <cmath>
#include <algorithm>

Player::Player(glm::vec3 spawnPosition) : position_(spawnPosition) {}

glm::vec3 Player::eyePosition() const {
    return position_ + glm::vec3(0.0f, kEyeOffset, 0.0f);
}

bool Player::collidesAt(World& world, const glm::vec3& pos) const {
    // AABB centered on (x,z), feet at pos.y, head at pos.y + kHeight.
    const int minX = static_cast<int>(std::floor(pos.x - kHalfWidth));
    const int maxX = static_cast<int>(std::floor(pos.x + kHalfWidth));
    const int minY = static_cast<int>(std::floor(pos.y));
    const int maxY = static_cast<int>(std::floor(pos.y + kHeight));
    const int minZ = static_cast<int>(std::floor(pos.z - kHalfWidth));
    const int maxZ = static_cast<int>(std::floor(pos.z + kHalfWidth));

    for (int y = minY; y <= maxY; ++y) {
        for (int z = minZ; z <= maxZ; ++z) {
            for (int x = minX; x <= maxX; ++x) {
                if (world.isSolidAt(x, y, z)) {
                    return true;
                }
            }
        }
    }
    return false;
}

void Player::moveAxis(World& world, float& posComponent, float delta, int axis) {
    if (delta == 0.0f) return;
    glm::vec3 trial = position_;
    float* comp = (axis == 0) ? &trial.x : (axis == 1) ? &trial.y : &trial.z;
    *comp += delta;

    if (!collidesAt(world, trial)) {
        posComponent += delta;
    } else {
        // Collision on this axis: zero out velocity along it.
        if (axis == 0) velocity_.x = 0.0f;
        if (axis == 1) { velocity_.y = 0.0f; if (delta < 0.0f) onGround_ = true; }
        if (axis == 2) velocity_.z = 0.0f;
    }
}

void Player::update(float dt, World& world, const Camera& camera,
                     bool forward, bool backward, bool left, bool right,
                     bool jump, bool sneak) {
    glm::vec3 flatFront = camera.front();
    flatFront.y = 0.0f;
    if (glm::length(flatFront) > 1e-6f) flatFront = glm::normalize(flatFront);

    glm::vec3 flatRight = camera.right();
    flatRight.y = 0.0f;
    if (glm::length(flatRight) > 1e-6f) flatRight = glm::normalize(flatRight);

    glm::vec3 wishDir(0.0f);
    if (forward) wishDir += flatFront;
    if (backward) wishDir -= flatFront;
    if (right) wishDir += flatRight;
    if (left) wishDir -= flatRight;
    if (glm::length(wishDir) > 1e-6f) wishDir = glm::normalize(wishDir);

    const float speed = sneak ? sneakSpeed_ : walkSpeed_;
    velocity_.x = wishDir.x * speed;
    velocity_.z = wishDir.z * speed;

    if (jump && onGround_) {
        velocity_.y = jumpSpeed_;
        onGround_ = false;
    }

    // Gravity integration.
    velocity_.y -= gravity_ * dt;
    velocity_.y = std::clamp(velocity_.y, -50.0f, jumpSpeed_);

    onGround_ = false;

    // Resolve collision per axis so the player slides along walls/ground
    // instead of stopping dead on diagonal contact.
    moveAxis(world, position_.x, velocity_.x * dt, 0);
    moveAxis(world, position_.y, velocity_.y * dt, 1);
    moveAxis(world, position_.z, velocity_.z * dt, 2);

    // Re-check ground contact explicitly in case vertical velocity was zero
    // this frame (e.g. standing still) so jump remains available.
    if (!onGround_) {
        glm::vec3 below = position_;
        below.y -= 0.05f;
        if (collidesAt(world, below)) {
            onGround_ = true;
        }
    }
}
