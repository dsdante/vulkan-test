#include "window.hpp"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <iostream>
#include <stdexcept>

Window& Window::instance() {
    static Window instance;
    return instance;
}

Window::Window() {
    glfwSetErrorCallback([](int code, const char* description) {
        std::cerr << "GLFW error " << code << ": " << (description ? description : "<no description>") << '\n';
    });

    auto formatLastGlfwError = []() {
        const char* description;
        int code = glfwGetError(&description);
        return '(' + std::to_string(code) + ") " + (description ? description : "<no description>");
    };

    if (!glfwInit()) {
        throw std::runtime_error("Cannot initialize GLFW: " + formatLastGlfwError());
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan", nullptr, nullptr);
    if (!window) {
        throw std::runtime_error("Cannot create a GLFW window: " + formatLastGlfwError());
    }
}

void Window::run() {
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
    }
}


Window::~Window() {
    glfwTerminate();
}
