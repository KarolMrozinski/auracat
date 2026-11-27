#pragma once

#include <vulkan/vulkan.hpp>

namespace AuraCat {

class VulkanContext;
class VulkanRenderer;

class Application {
public:
    Application();
    ~Application();

    // Initialize the application
    bool initialize();

    // Run the main loop
    void run();

private:
    std::unique_ptr<VulkanContext> context;
    std::unique_ptr<VulkanRenderer> renderer;
};

} // namespace AuraCat