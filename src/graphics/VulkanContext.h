#ifndef VULKAN_CONTEXT_H
#define VULKAN_CONTEXT_H

#include <vulkan/vulkan.hpp>
#include <vector>

namespace AuraCat {

class VulkanContext {
public:
    static uint32_t findMemoryType(vk::Device device, uint32_t typeFilter, vk::MemoryPropertyFlags properties);
    
    // Add other context-related methods as needed
};

} // namespace AuraCat

#endif // VULKAN_CONTEXT_H