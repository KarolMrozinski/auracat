cmake_minimum_required(VERSION 3.20)
project(AuraCatEngine)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Find required packages
find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(OpenMP REQUIRED)

# Create the main executable
add_executable(${PROJECT_NAME}
    # Core files
    src/core/main.cpp
    src/core/WindowContext.cpp
    src/core/VulkanContext.cpp
    
    # Math files
    src/math/vector.cpp
    src/math/matrix.cpp
    
    # Procedural files
    src/procedural/SDFGenerator.cpp
    src/procedural/ChunkManager.cpp
    
    # Physics files
    src/physics/FurSimulation.cpp
    src/physics/WindSolver.cpp
    
    # Game files
    src/game/CameraController.cpp
    src/game/QuadrupedIK.cpp
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE 
    src/core
    src/math
    src/procedural
    src/physics
    src/game
    ${Vulkan_INCLUDE_DIRS}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} 
    Vulkan::Vulkan
    glfw
    glm::glm
    OpenMP::OpenMP_CXX
)

# Compiler-specific settings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX /EHsc)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic -Werror)
endif()

# Enable C++23 features
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)

# Add definitions for Windows
if(WIN32)
    target_compile_definitions(${PROJECT_NAME} PRIVATE _WIN32_WINNT=0x0A00)
endif()