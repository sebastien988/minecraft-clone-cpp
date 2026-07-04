#pragma once

#include <memory>
#include "Window.hpp"
#include "Shader.hpp"
#include "TextureAtlas.hpp"
#include "World.hpp"
#include "Player.hpp"
#include "Camera.hpp"
#include "Block.hpp"

// Top-level application/game object: owns all subsystems, runs the main
// loop, and wires input to world editing (break/place) and player movement.
class App {
public:
    App();
    ~App();

    void run();

private:
    void processInput(float dt);
    void handleMouseMove(double x, double y);
    void handleMouseButton(int button, int action, int mods);
    void handleKey(int key, int action, int mods);
    void render();
    void breakBlock();
    void placeBlock();

    std::unique_ptr<Window> window_;
    std::unique_ptr<Shader> shader_;
    std::unique_ptr<TextureAtlas> atlas_;
    std::unique_ptr<World> world_;
    std::unique_ptr<Player> player_;
    std::unique_ptr<Camera> camera_;

    bool firstMouse_ = true;
    double lastMouseX_ = 0.0;
    double lastMouseY_ = 0.0;

    bool wantsBreak_ = false;
    bool wantsPlace_ = false;

    BlockId selectedBlock_ = BlockId::Dirt;

    float lastFrameTime_ = 0.0f;
};
