#pragma once

#include <glm/glm.hpp>

// First-person camera driven by yaw/pitch. Mouse deltas are applied via
// processMouse(); the first frame's jump is handled by the caller supplying
// deltas already relative to the previous cursor position (see App).
class Camera {
public:
    explicit Camera(glm::vec3 position = glm::vec3(0.0f, 80.0f, 0.0f));

    void processMouse(float dx, float dy);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjection(float aspect) const;

    const glm::vec3& position() const { return position_; }
    void setPosition(const glm::vec3& pos) { position_ = pos; }

    const glm::vec3& front() const { return front_; }
    const glm::vec3& right() const { return right_; }
    const glm::vec3& up() const { return up_; }

    float yaw() const { return yaw_; }
    float pitch() const { return pitch_; }

    float fovDegrees = 70.0f;
    float nearPlane = 0.05f;
    float farPlane = 500.0f;
    float mouseSensitivity = 0.1f;

private:
    void updateVectors();

    glm::vec3 position_;
    glm::vec3 front_{0.0f, 0.0f, -1.0f};
    glm::vec3 right_{1.0f, 0.0f, 0.0f};
    glm::vec3 up_{0.0f, 1.0f, 0.0f};
    glm::vec3 worldUp_{0.0f, 1.0f, 0.0f};

    float yaw_ = -90.0f;
    float pitch_ = 0.0f;
};
