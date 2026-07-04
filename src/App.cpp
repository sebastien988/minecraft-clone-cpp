#include "App.hpp"
#include "Raycaster.hpp"
#include "Common.hpp"
#include "ChunkMesh.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <cmath>

namespace {
constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 720;
constexpr float kMaxRaycastDistance = 6.0f;
}

App::App() {
    window_ = std::make_unique<Window>(kWindowWidth, kWindowHeight, "Voxel Clone");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    shader_ = std::make_unique<Shader>("shaders/block.vert", "shaders/block.frag");
    atlas_ = std::make_unique<TextureAtlas>("assets/atlas.png", 16, 4);
    world_ = std::make_unique<World>(/*seed=*/1337);

    const glm::vec3 spawn(0.0f, 90.0f, 0.0f);
    player_ = std::make_unique<Player>(spawn);
    camera_ = std::make_unique<Camera>(player_->eyePosition());

    window_->setMouseMoveCallback([this](double x, double y) { handleMouseMove(x, y); });
    window_->setMouseButtonCallback([this](int b, int a, int m) { handleMouseButton(b, a, m); });
    window_->setKeyCallback([this](int k, int a, int m) { handleKey(k, a, m); });
}

App::~App() = default;

void App::handleMouseMove(double x, double y) {
    if (firstMouse_) {
        lastMouseX_ = x;
        lastMouseY_ = y;
        firstMouse_ = false;
        return;
    }
    const float dx = static_cast<float>(x - lastMouseX_);
    const float dy = static_cast<float>(y - lastMouseY_);
    lastMouseX_ = x;
    lastMouseY_ = y;

    if (window_->isCursorGrabbed()) {
        camera_->processMouse(dx, dy);
    }
}

void App::handleMouseButton(int button, int action, int mods) {
    (void)mods;
    if (!window_->isCursorGrabbed() || action != GLFW_PRESS) {
        return;
    }
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        wantsBreak_ = true;
    } else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        wantsPlace_ = true;
    }
}

void App::handleKey(int key, int action, int mods) {
    (void)mods;
    if (action != GLFW_PRESS) {
        return;
    }
    if (key == GLFW_KEY_ESCAPE) {
        window_->toggleCursorGrabbed();
        firstMouse_ = true;
    }

    // Hotbar selection 1-7 maps to BlockId::Grass .. BlockId::Leaves.
    static const BlockId kHotbar[] = {
        BlockId::Grass, BlockId::Dirt, BlockId::Stone, BlockId::Sand,
        BlockId::Wood, BlockId::Leaves, BlockId::Stone,
    };
    if (key >= GLFW_KEY_1 && key <= GLFW_KEY_7) {
        const int slot = key - GLFW_KEY_1;
        if (slot >= 0 && slot < static_cast<int>(sizeof(kHotbar) / sizeof(kHotbar[0]))) {
            selectedBlock_ = kHotbar[slot];
        }
    }
}

void App::processInput(float dt) {
    // ESC toggle is edge-detected in handleKey(); nothing to poll here.
    const bool forward = window_->isKeyPressed(GLFW_KEY_W);
    const bool backward = window_->isKeyPressed(GLFW_KEY_S);
    const bool left = window_->isKeyPressed(GLFW_KEY_A);
    const bool right = window_->isKeyPressed(GLFW_KEY_D);
    const bool jump = window_->isKeyPressed(GLFW_KEY_SPACE);
    const bool sneak = window_->isKeyPressed(GLFW_KEY_LEFT_SHIFT);

    player_->update(dt, *world_, *camera_, forward, backward, left, right, jump, sneak);
    camera_->setPosition(player_->eyePosition());

    if (wantsBreak_) {
        breakBlock();
        wantsBreak_ = false;
    }
    if (wantsPlace_) {
        placeBlock();
        wantsPlace_ = false;
    }
}

void App::breakBlock() {
    auto hit = Raycaster::raycast(*world_, camera_->position(), camera_->front(), kMaxRaycastDistance);
    if (hit) {
        world_->setBlock(hit->blockPos.x, hit->blockPos.y, hit->blockPos.z, BlockId::Air);
    }
}

void App::placeBlock() {
    auto hit = Raycaster::raycast(*world_, camera_->position(), camera_->front(), kMaxRaycastDistance);
    if (!hit) {
        return;
    }
    const glm::ivec3 placePos = hit->blockPos + hit->normal;

    // Avoid placing a block directly inside the player's own AABB.
    const glm::vec3 feet = player_->position();
    const glm::ivec3 feetVoxel(static_cast<int>(std::floor(feet.x)),
                                static_cast<int>(std::floor(feet.y)),
                                static_cast<int>(std::floor(feet.z)));
    const glm::ivec3 headVoxel(feetVoxel.x, static_cast<int>(std::floor(feet.y + Player::kHeight)), feetVoxel.z);
    if (placePos == feetVoxel || placePos == headVoxel) {
        return;
    }

    world_->setBlock(placePos.x, placePos.y, placePos.z, selectedBlock_);
}

void App::render() {
    glClearColor(0.5f, 0.7f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader_->use();
    atlas_->bind(0);
    shader_->setInt("uAtlas", 0);
    shader_->setMat4("uView", camera_->getViewMatrix());
    shader_->setMat4("uProjection", camera_->getProjection(window_->aspectRatio()));

    const glm::vec3 playerPos = player_->position();
    const int renderDistance = world_->renderDistanceChunks();
    int playerChunkX, playerChunkZ;
    World::worldToChunk(static_cast<int>(std::floor(playerPos.x)), static_cast<int>(std::floor(playerPos.z)),
                         playerChunkX, playerChunkZ);

    for (auto& [key, chunkPtr] : world_->chunks()) {
        const int dx = chunkPtr->chunkX() - playerChunkX;
        const int dz = chunkPtr->chunkZ() - playerChunkZ;
        if (dx * dx + dz * dz > renderDistance * renderDistance) {
            continue; // simple distance culling
        }
        if (ChunkMesh* mesh = chunkPtr->mesh()) {
            mesh->draw();
        }
    }
}

void App::run() {
    lastFrameTime_ = static_cast<float>(glfwGetTime());

    while (!window_->shouldClose()) {
        const float now = static_cast<float>(glfwGetTime());
        const float dt = now - lastFrameTime_;
        lastFrameTime_ = now;

        window_->pollEvents();
        processInput(dt);
        world_->update(player_->position(), *atlas_);
        render();
        window_->swapBuffers();
    }
}
