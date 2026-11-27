#pragma once

#include <vulkan/vulkan.hpp>
#include <string>
#include <vector>

namespace AuraCat {

class VulkanContext {
public:
    VulkanContext();
    ~VulkanContext();

    // Initialize the Vulkan instance with required extensions and layers
    bool initialize(const std::string& appName, uint32_t appVersion);

    // Getters
    vk::Instance getInstance() const { return instance; }
    vk::PhysicalDevice getPhysicalDevice() const { return physicalDevice; }
    vk::Device getDevice() const { return device; }

private:
    void createInstance(const std::string& appName, uint32_t appVersion);
    void selectPhysicalDevice();
    
    // Vulkan objects
    vk::Instance instance;
    vk::PhysicalDevice physicalDevice;
    vk::Device device;
};

} // namespace AuraCat