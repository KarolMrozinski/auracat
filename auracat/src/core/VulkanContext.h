#ifndef VULKAN_CONTEXT_H
#define VULKAN_CONTEXT_H

#include <vulkan/vulkan.h>
#include "WindowContext.h"

struct VulkanContext 
{
    VkInstance instance;
    VkPhysicalDevice physicalDevice;
    VkDevice device;
    VkSurfaceKHR surface;
    
    // Queue handles
    uint32_t graphicsQueueFamilyIndex;
    uint32_t presentQueueFamilyIndex;
    VkQueue graphicsQueue;
    VkQueue presentQueue;
    
    // Swapchain
    VkSwapchainKHR swapchain;
    VkFormat swapchainFormat;
    VkExtent2D swapchainExtent;
    
    // Ray tracing properties (for future use)
    VkPhysicalDeviceRayTracingPipelinePropertiesKHR rtProps;
};

VulkanContext createVulkanContext(const WindowContext& window);
void cleanupVulkanContext(VulkanContext& context);
void renderFrame(VulkanContext& context);

#endif // VULKAN_CONTEXT_H