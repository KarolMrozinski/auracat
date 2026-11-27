#include "VulkanContext.h"
#include <iostream>

namespace AuraCat {

VulkanContext::VulkanContext() : instance(VK_NULL_HANDLE), physicalDevice(VK_NULL_HANDLE), device(VK_NULL_HANDLE) {}

VulkanContext::~VulkanContext() {
    if (device) {
        device.destroy();
    }
    if (instance) {
        instance.destroy();
    }
}

bool VulkanContext::initialize(const std::string& appName, uint32_t appVersion) {
    try {
        // Create the Vulkan instance
        createInstance(appName, appVersion);
        
        // Select a physical device
        selectPhysicalDevice();

        return true;
    } catch (const std::exception& e) {
        std::cerr << "Failed to initialize Vulkan context: " << e.what() << std::endl;
        return false;
    }
}

void VulkanContext::createInstance(const std::string& appName, uint32_t appVersion) {
    // Check for required instance extensions
    std::vector<const char*> requiredExtensions = {
        VK_KHR_SURFACE_EXTENSION_NAME,
#if defined(_WIN32)
        VK_KHR_WIN32_SURFACE_EXTENSION_NAME,
#elif defined(__linux__)
        VK_KHR_XLIB_SURFACE_EXTENSION_NAME,
#endif
    };

    // Check for validation layers support (only in debug builds)
#ifdef _DEBUG
    std::vector<const char*> requiredLayers = {"VK_LAYER_KHRONOS_validation"};
#else
    std::vector<const char*> requiredLayers;
#endif

    // Application info
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = appName.c_str();
    appInfo.applicationVersion = appVersion;
    appInfo.pEngineName = "AuraCat Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_4;

    // InstanceCreateInfo
    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    
    // Extensions and layers
    createInfo.enabledExtensionCount = static_cast<uint32_t>(requiredExtensions.size());
    createInfo.ppEnabledExtensionNames = requiredExtensions.data();
    createInfo.enabledLayerCount = static_cast<uint32_t>(requiredLayers.size());
    createInfo.ppEnabledLayerNames = requiredLayers.data();

    // Create the instance
    VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);
    if (result != VK_SUCCESS) {
        throw std::runtime_error("Failed to create Vulkan instance");
    }
}

void VulkanContext::selectPhysicalDevice() {
    // Get all physical devices
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    
    if (deviceCount == 0) {
        throw std::runtime_error("No suitable GPU found");
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

    // Find a device that supports Vulkan 1.4 and required extensions
    for (const auto& device : devices) {
        VkPhysicalDeviceProperties properties;
        vkGetPhysicalDeviceProperties(device, &properties);

        if (properties.apiVersion < VK_API_VERSION_1_4) {
            continue; // Skip devices that don't support Vulkan 1.4
        }

        // Check for required extensions on this device
        uint32_t extensionCount = 0;
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);
        
        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

        bool hasRequiredExtensions = true;
        // Check for required extensions
        const std::vector<const char*> requiredExtensions = {
            VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME,
            VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME,
            VK_EXT_MESH_SHADER_EXTENSION_NAME
        };

        for (const auto& extension : requiredExtensions) {
            bool found = false;
            for (const auto& availableExtension : availableExtensions) {
                if (strcmp(extension, availableExtension.extensionName) == 0) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                hasRequiredExtensions = false;
                break;
            }
        }

        if (hasRequiredExtensions) {
            physicalDevice = device;
            break;
        }
    }

    if (physicalDevice == VK_NULL_HANDLE) {
        throw std::runtime_error("No suitable GPU found with required extensions");
    }
}

} // namespace AuraCat