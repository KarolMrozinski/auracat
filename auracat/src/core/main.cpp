#include "WindowContext.h"
#include "VulkanContext.h"

int main(int argc, char* argv[])
{
    // Create window context
    WindowContext window = createWindowContext("AuraCat Engine", 1920, 1080);
    
    // Initialize Vulkan context
    VulkanContext vkContext = createVulkanContext(window);
    
    // Main loop
    while (!window.shouldClose())
    {
        window.pollEvents();
        
        // Render frame
        renderFrame(vkContext);
    }
    
    // Cleanup
    cleanupVulkanContext(vkContext);
    destroyWindowContext(window);
    
    return 0;
}