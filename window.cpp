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

    // GLFW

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


    // Vulkan

#ifndef NDEBUG
    // Validation layers
    const std::vector<char const*> requiredLayers = {
        "VK_LAYER_KHRONOS_validation",
    };
    auto layers = context.enumerateInstanceLayerProperties();
    auto unsupportedLayer = std::ranges::find_if(
        requiredLayers,
        [&layers](auto const &requiredLayer) {
            return std::ranges::none_of(
                layers,
                [&requiredLayer](auto const &layer) {
                    return std::strcmp(layer.layerName, requiredLayer) == 0;
            });
        });
    if (unsupportedLayer != requiredLayers.end()) {
        throw std::runtime_error("Validation layer " + std::string(*unsupportedLayer) + " not supported.");
    }
#endif

    // Extensions
    uint32_t glfwExtensionCount;
    auto glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
    std::vector requiredExtensions(glfwExtensions, glfwExtensions + glfwExtensionCount);
    auto extensions = context.enumerateInstanceExtensionProperties();
    auto unsupportedExtension = std::ranges::find_if(
        requiredExtensions,
        [&extensions](auto const &requiredExtension) {
            return std::ranges::none_of(
                extensions,
                [requiredExtension](auto const &extension) {
                    return std::strcmp(extension.extensionName, requiredExtension) == 0;
                });
        });
    if (unsupportedExtension != requiredExtensions.end()) {
        throw std::runtime_error("Required extension " + std::string(*unsupportedExtension) + " not supported.");
    }

    constexpr vk::ApplicationInfo applicationInfo { .apiVersion = vk::ApiVersion14 };

    vk::InstanceCreateInfo createInfo {
        .pApplicationInfo = &applicationInfo,
    #ifndef NDEBUG
        .enabledLayerCount = static_cast<uint32_t>(requiredLayers.size()),
        .ppEnabledLayerNames = requiredLayers.data(),
    #endif
        .enabledExtensionCount = static_cast<uint32_t>(requiredExtensions.size()),
        .ppEnabledExtensionNames = requiredExtensions.data(),
    };

    vkInstance = vk::raii::Instance(context, createInfo);
}


void Window::run() {
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
    }
}


Window::~Window() {
    glfwTerminate();
}
