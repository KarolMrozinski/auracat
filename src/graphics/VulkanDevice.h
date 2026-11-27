#pragma once

#include <vulkan/vulkan.hpp>
#include <string>
#include <vector>

namespace AuraCat {

class VulkanDevice {
public:
    VulkanDevice(vk::PhysicalDevice physicalDevice, vk::Instance instance);
    ~VulkanDevice();

    // Initialize the logical device with required features
    bool initialize(const std::vector<const char*>& extensions);

    // Getters
    vk::Device getDevice() const { return device; }
    vk::Queue getGraphicsQueue() const { return graphicsQueue; }
    uint32_t getGraphicsQueueFamilyIndex() const { return graphicsQueueFamilyIndex; }

private:
    void createLogicalDevice(vk::PhysicalDevice physicalDevice, 
                           const std::vector<const char*>& extensions);
    
    // Vulkan objects
    vk::Device device;
    vk::Queue graphicsQueue;
    uint32_t graphicsQueueFamilyIndex;
};

} // namespace AuraCat