#include <iostream>
#include <vulkan/vulkan_raii.hpp>

int main() {
    std::cout << vk::to_string(vk::Result::eSuccess) << std::endl;
}
