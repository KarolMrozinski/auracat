#include "VulkanContext.h"
#include <iostream>
#include <vector>

// Helper function to check Vulkan result
#define VK_CHECK(x) \
    do { \
        VkResult result = x; \
        if (result != VK_SUCCESS) { \
            std::cerr << "Vulkan error at " << __FILE__ << ":" << __LINE__ << " - " << result << std::endl; \
            exit(EXIT_FAILURE); \
        } \
    } while(0)

VulkanContext createVulkanContext(const WindowContext& window)
{
    VulkanContext context = {};
    
    // Create Vulkan instance
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "AuraCat Engine";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "AuraCat Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_3;
    
    // Instance extensions
    std::vector<const char*> instanceExtensions = {
        VK_KHR_SURFACE_EXTENSION_NAME,
#ifdef _WIN32
        VK_KHR_WIN32_SURFACE_EXTENSION_NAME,
#endif
        VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME,
        VK_EXT_DEBUG_UTILS_EXTENSION_NAME
    };
    
    // Validation layers (only in debug builds)
#ifndef NDEBUG
    std::vector<const char*> validationLayers = {
        "VK_LAYER_KHRONOS_validation"
    };
    
    VkInstanceCreateInfo instanceInfo{};
    instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instanceInfo.pApplicationInfo = &appInfo;
    instanceInfo.enabledExtensionCount = static_cast<uint32_t>(instanceExtensions.size());
    instanceInfo.ppEnabledExtensionNames = instanceExtensions.data();
    instanceInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
    instanceInfo.ppEnabledLayerNames = validationLayers.data();
    
    VK_CHECK(vkCreateInstance(&instanceInfo, nullptr, &context.instance));
#else
    VkInstanceCreateInfo instanceInfo{};
    instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instanceInfo.pApplicationInfo = &appInfo;
    instanceInfo.enabledExtensionCount = static_cast<uint32_t>(instanceExtensions.size());
    instanceInfo.ppEnabledExtensionNames = instanceExtensions.data();
    
    VK_CHECK(vkCreateInstance(&instanceInfo, nullptr, &context.instance));
#endif
    
    // Create surface
    VkSurfaceKHR surface;
#ifdef _WIN32
    VkWin32SurfaceCreateInfoKHR surfaceCreateInfo{};
    surfaceCreateInfo.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
    surfaceCreateInfo.hwnd = glfwGetWin32Window(window.window);
    surfaceCreateInfo.hinstance = GetModuleHandle(nullptr);
    
    VK_CHECK(vkCreateWin32SurfaceKHR(context.instance, &surfaceCreateInfo, nullptr, &surface));
#else
    // For other platforms, create a dummy surface or handle accordingly
    surface = VK_NULL_HANDLE;
#endif
    
    context.surface = surface;
    
    // Find a suitable physical device with ray tracing support
    uint32_t deviceCount = 0;
    VK_CHECK(vkEnumeratePhysicalDevices(context.instance, &deviceCount, nullptr));
    
    if (deviceCount == 0)
    {
        std::cerr << "No Vulkan compatible GPU found" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    std::vector<VkPhysicalDevice> physicalDevices(deviceCount);
    VK_CHECK(vkEnumeratePhysicalDevices(context.instance, &deviceCount, physicalDevices.data()));
    
    // Find a device that supports ray tracing
    VkPhysicalDevice selectedDevice = VK_NULL_HANDLE;
    for (const auto& device : physicalDevices)
    {
        uint32_t queueFamilyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);
        
        std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());
        
        // Check if this device supports both graphics and presentation
        bool graphicsQueueFound = false;
        bool presentQueueFound = false;
        uint32_t graphicsQueueIndex = 0;
        uint32_t presentQueueIndex = 0;
        
        for (uint32_t i = 0; i < queueFamilyCount; ++i)
        {
            if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
            {
                graphicsQueueFound = true;
                graphicsQueueIndex = i;
            }
            
            VkBool32 presentSupport = false;
            vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
            if (presentSupport)
            {
                presentQueueFound = true;
                presentQueueIndex = i;
            }
            
            if (graphicsQueueFound && presentQueueFound)
                break;
        }
        
        // Check for ray tracing support
        VkPhysicalDeviceRayTracingPipelinePropertiesKHR rtProps{};
        rtProps.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_PROPERTIES_KHR;
        VkPhysicalDeviceProperties2 deviceProps2{};
        deviceProps2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
        deviceProps2.pNext = &rtProps;
        vkGetPhysicalDeviceProperties2(device, &deviceProps2);
        
        if (graphicsQueueFound && presentQueueFound)
        {
            // Check for ray tracing support
            VkPhysicalDeviceFeatures2 features2{};
            features2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
            
            // Query for ray tracing feature
            VkPhysicalDeviceRayTracingPipelineFeaturesKHR rtFeatures{};
            rtFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR;
            features2.pNext = &rtFeatures;
            
            vkGetPhysicalDeviceFeatures2(device, &features2);
            
            if (rtFeatures.rayTracingPipeline)
            {
                selectedDevice = device;
                context.graphicsQueueFamilyIndex = graphicsQueueIndex;
                context.presentQueueFamilyIndex = presentQueueIndex;
                break;
            }
        }
    }
    
    if (selectedDevice == VK_NULL_HANDLE)
    {
        std::cerr << "No suitable Vulkan device found with ray tracing support" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    context.physicalDevice = selectedDevice;
    
    // Create logical device
    float queuePriority = 1.0f;
    VkDeviceQueueCreateInfo queueCreateInfo{};
    queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queueCreateInfo.queueFamilyIndex = context.graphicsQueueFamilyIndex;
    queueCreateInfo.queueCount = 1;
    queueCreateInfo.pQueuePriorities = &queuePriority;
    
    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos(1, queueCreateInfo);
    
    // Device extensions
    std::vector<const char*> deviceExtensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        VK_KHR_RAY_TRACING_PIPELINE_EXTENSION_NAME,
        VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME,
        VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME,
        VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME
    };
    
    VkDeviceCreateInfo deviceCreateInfo{};
    deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceCreateInfo.pQueueCreateInfos = queueCreateInfos.data();
    deviceCreateInfo.queueCreateInfoCount = 1;
    deviceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
    deviceCreateInfo.ppEnabledExtensionNames = deviceExtensions.data();
    
#ifndef NDEBUG
    deviceCreateInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
    deviceCreateInfo.ppEnabledLayerNames = validationLayers.data();
#endif
    
    VkPhysicalDeviceFeatures2 features{};
    features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    
    // Enable ray tracing feature
    VkPhysicalDeviceRayTracingPipelineFeaturesKHR rtFeature{};
    rtFeature.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR;
    rtFeature.rayTracingPipeline = VK_TRUE;
    
    features.pNext = &rtFeature;
    deviceCreateInfo.pEnabledFeatures = &features.features;
    
    VK_CHECK(vkCreateDevice(selectedDevice, &deviceCreateInfo, nullptr, &context.device));
    
    // Get queues
    vkGetDeviceQueue(context.device, context.graphicsQueueFamilyIndex, 0, &context.graphicsQueue);
    vkGetDeviceQueue(context.device, context.presentQueueFamilyIndex, 0, &context.presentQueue);
    
    return context;
}

void cleanupVulkanContext(VulkanContext& context)
{
    if (context.swapchain != VK_NULL_HANDLE)
    {
        vkDestroySwapchainKHR(context.device, context.swapchain, nullptr);
    }
    
    if (context.surface != VK_NULL_HANDLE)
    {
        vkDestroySurfaceKHR(context.instance, context.surface, nullptr);
    }
    
    if (context.device != VK_NULL_HANDLE)
    {
        vkDestroyDevice(context.device, nullptr);
    }
    
    if (context.instance != VK_NULL_HANDLE)
    {
        vkDestroyInstance(context.instance, nullptr);
    }
}

void renderFrame(VulkanContext& context)
{
    // Placeholder for frame rendering
    // In a full implementation, this would:
    // 1. Acquire next image from swapchain
    // 2. Record command buffers with ray tracing passes
    // 3. Submit to queue
    // 4. Present the rendered image
    
    // For now, just do a simple wait for presentation
    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    
    // In a real implementation we would have actual swapchain images and command buffers here
}