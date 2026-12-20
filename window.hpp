#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>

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

    GLFWwindow* window;
    vk::raii::Context context;
    vk::raii::Instance vkInstance = nullptr;
    vk::raii::PhysicalDevice physicalDevice = nullptr;

    Window();
    ~Window();
};
