#include "Application.h"
#include "../graphics/VulkanContext.h"
#include "../graphics/VulkanRenderer.h"

namespace AuraCat {

Application::Application() : context(nullptr), renderer(nullptr) {}

Application::~Application() = default;

bool Application::initialize() {
    try {
        // Initialize Vulkan context
        context = std::make_unique<VulkanContext>();
        
        if (!context->initialize("AuraCat Engine", VK_MAKE_VERSION(1, 0, 0))) {
            return false;
        }

        // Create renderer with dynamic rendering enabled
        renderer = std::make_unique<VulkanRenderer>(*context);
        
        if (!renderer->initialize(800, 600)) { // Assuming initial window size
            return false;
        }
        
        return true;
    } catch (const std::exception& e) {
        // Log error and handle gracefully
        return false;
    }
}

void Application::run() {
    // Main loop would go here in later phases
    // For now, just do a placeholder render frame call
    
    if (renderer) {
        renderer->renderFrame();
    }
}

} // namespace AuraCat