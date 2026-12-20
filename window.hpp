#pragma once

struct GLFWwindow;

// Singleton GLFW window
class Window {
public:
    static Window& instance();

    Window(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(const Window&) = delete;
    Window& operator=(Window&&) = delete;

    void run();

private:
    const int WIDTH = 800;
    const int HEIGHT = 600;

    GLFWwindow *window;

    Window();
    ~Window();
};
