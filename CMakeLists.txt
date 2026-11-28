cmake_minimum_required(VERSION 3.20)
project(AuraCatEngine VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Vulkan
find_package(Vulkan REQUIRED)

# Create executable
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/graphics/VulkanContext.cpp
    src/graphics/VulkanDevice.cpp
    src/graphics/VulkanSwapchain.cpp
    src/graphics/VulkanRenderer.cpp
    src/core/Application.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE 
    src/
    ${Vulkan_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} 
    ${Vulkan_LIBRARIES}
    user32
    gdi32
    shell32
)

# Enable warnings and debug symbols
target_compile_options(${PROJECT_NAME} PRIVATE 
    $<$<CONFIG:Debug>:/W4>
    $<$<CONFIG:Release>:/W3>
)