cmake_minimum_required(VERSION 3.12)
project(vulkan-test VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_executable(vulkan-test
    main.cpp
    window.cpp
)

target_link_libraries(vulkan-test glfw)
