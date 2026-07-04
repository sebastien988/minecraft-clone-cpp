#pragma once

#include <functional>
#include <string>

struct GLFWwindow;

// Thin RAII wrapper around a GLFW window + OpenGL 3.3 core context.
// Owns input callback dispatch: consumers register std::function callbacks
// instead of dealing with raw GLFW C callbacks directly.
class Window {
public:
    using KeyCallback = std::function<void(int key, int action, int mods)>;
    using MouseMoveCallback = std::function<void(double x, double y)>;
    using MouseButtonCallback = std::function<void(int button, int action, int mods)>;
    using ScrollCallback = std::function<void(double xoffset, double yoffset)>;

    Window(int width, int height, const std::string& title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool shouldClose() const;
    void swapBuffers();
    void pollEvents();

    int width() const { return width_; }
    int height() const { return height_; }
    float aspectRatio() const { return height_ > 0 ? static_cast<float>(width_) / static_cast<float>(height_) : 1.0f; }

    GLFWwindow* handle() const { return window_; }

    void setCursorGrabbed(bool grabbed);
    bool isCursorGrabbed() const { return cursorGrabbed_; }
    void toggleCursorGrabbed();

    bool isKeyPressed(int key) const;
    bool isMouseButtonPressed(int button) const;

    void setKeyCallback(KeyCallback cb) { keyCallback_ = std::move(cb); }
    void setMouseMoveCallback(MouseMoveCallback cb) { mouseMoveCallback_ = std::move(cb); }
    void setMouseButtonCallback(MouseButtonCallback cb) { mouseButtonCallback_ = std::move(cb); }
    void setScrollCallback(ScrollCallback cb) { scrollCallback_ = std::move(cb); }

private:
    static void framebufferSizeCallback(GLFWwindow* w, int width, int height);
    static void keyCallbackTrampoline(GLFWwindow* w, int key, int scancode, int action, int mods);
    static void cursorPosCallbackTrampoline(GLFWwindow* w, double x, double y);
    static void mouseButtonCallbackTrampoline(GLFWwindow* w, int button, int action, int mods);
    static void scrollCallbackTrampoline(GLFWwindow* w, double xoffset, double yoffset);

    GLFWwindow* window_ = nullptr;
    int width_;
    int height_;
    bool cursorGrabbed_ = true;

    KeyCallback keyCallback_;
    MouseMoveCallback mouseMoveCallback_;
    MouseButtonCallback mouseButtonCallback_;
    ScrollCallback scrollCallback_;
};
