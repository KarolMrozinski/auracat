#include "WindowContext.h"
#include <iostream>

WindowContext createWindowContext(const char* title, int width, int height)
{
    WindowContext context;
    
    // Initialize GLFW
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return {nullptr, 0, 0};
    }
    
    // Set window hints for Vulkan compatibility
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    
    // Create the window
    context.window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!context.window)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return {nullptr, 0, 0};
    }
    
    context.width = width;
    context.height = height;
    
    // Set up window resize callback
    glfwSetFramebufferSizeCallback(context.window, [](GLFWwindow* window, int width, int height)
    {
        // Handle framebuffer resize
        if (width > 0 && height > 0)
        {
            // In a real implementation, we would update the Vulkan swapchain here
        }
    });
    
    return context;
}

void destroyWindowContext(WindowContext& context)
{
    if (context.window)
    {
        glfwDestroyWindow(context.window);
        context.window = nullptr;
    }
    glfwTerminate();
}