#include "VulkanDevice.h"
#include <iostream>

namespace AuraCat {

VulkanDevice::VulkanDevice(vk::PhysicalDevice physicalDevice, vk::Instance instance)
    : device(VK_NULL_HANDLE), graphicsQueue(VK_NULL_HANDLE) {
}

VulkanDevice::~VulkanDevice() {
    if (device) {
        device.destroy();
    }
}

bool VulkanDevice::initialize(const std::vector<const char*>& extensions) {
    try {
        createLogicalDevice(physicalDevice, extensions);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Failed to initialize Vulkan device: " << e.what() << std::endl;
        return false;
    }
}

void VulkanDevice::createLogicalDevice(vk::PhysicalDevice physicalDevice,
                                     const std::vector<const char*>& extensions) {
    // Get queue family properties
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, nullptr);
    
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, queueFamilies.data());
    
    // Find a graphics queue family
    uint32_t graphicsQueueFamilyIndex = UINT32_MAX;
    for (uint32_t i = 0; i < queueFamilyCount; ++i) {
        if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            graphicsQueueFamilyIndex = i;
            break;
        }
    }

    if (graphicsQueueFamilyIndex == UINT32_MAX) {
        throw std::runtime_error("Failed to find a suitable queue family for graphics");
    }

    // Check required device features
    VkPhysicalDeviceFeatures2 features2{};
    features2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    
    // Enable mesh shader features
    VkPhysicalDeviceMeshShaderFeaturesEXT meshShaderFeatures{};
    meshShaderFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_EXT;
    meshShaderFeatures.taskShader = VK_TRUE;
    meshShaderFeatures.meshShader = VK_TRUE;
    
    // Chain the extension feature structures
    features2.pNext = &meshShaderFeatures;

    vkGetPhysicalDeviceFeatures2(physicalDevice, &features2);

    // QueueCreateInfo for logical device creation
    VkDeviceQueueCreateInfo queueCreateInfo{};
    queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queueCreateInfo.queueFamilyIndex = graphicsQueueFamilyIndex;
    queueCreateInfo.queueCount = 1; // We'll need just one queue for now
    
    float queuePriority = 1.0f;
    queueCreateInfo.pQueuePriorities = &queuePriority;

    // DeviceCreateInfo
    VkDeviceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    createInfo.queueCreateInfoCount = 1;
    createInfo.pQueueCreateInfos = &queueCreateInfo;
    
    // Extensions and features
    createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    createInfo.ppEnabledExtensionNames = extensions.data();
    createInfo.pNext = &features2;

    VkResult result = vkCreateDevice(physicalDevice, &createInfo, nullptr, &device);
    if (result != VK_SUCCESS) {
        throw std::runtime_error("Failed to create logical device");
    }

    // Get queue handle
    vkGetDeviceQueue(device, graphicsQueueFamilyIndex, 0, &graphicsQueue);

    this->graphicsQueueFamilyIndex = graphicsQueueFamilyIndex;
}

} // namespace AuraCat