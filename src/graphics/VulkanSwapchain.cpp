#include "VulkanSwapchain.h"
#include <iostream>

namespace AuraCat {

VulkanSwapchain::VulkanSwapchain(vk::Device device, vk::SurfaceKHR surface) 
    : device(device), swapchain(VK_NULL_HANDLE) {}

VulkanSwapchain::~VulkanSwapchain() {
    if (swapchain) {
        device.destroySwapchainKHR(swapchain);
    }
}

bool VulkanSwapchain::initialize(uint32_t width, uint32_t height) {
    try {
        createSwapchain(nullptr, width, height);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Failed to initialize swapchain: " << e.what() << std::endl;
        return false;
    }
}

void VulkanSwapchain::createSwapchain(vk::SurfaceKHR surface, uint32_t width, uint32_t height) {
    // Get surface capabilities
    VkSurfaceCapabilitiesKHR capabilities;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
        device.getPhysicalDevice(), 
        surface, 
        &capabilities);

    if (capabilities.currentExtent.width != 0xFFFFFFFF) {
        width = capabilities.currentExtent.width;
        height = capabilities.currentExtent.height;
    }

    // Get supported formats
    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(
        device.getPhysicalDevice(), 
        surface, 
        &formatCount, 
        nullptr);
    
    std::vector<VkSurfaceFormatKHR> formats(formatCount);
    vkGetPhysicalDeviceSurfaceFormatsKHR(
        device.getPhysicalDevice(), 
        surface, 
        &formatCount, 
        formats.data());

    // Choose a format (prefer RGBA8)
    VkSurfaceFormatKHR surfaceFormat = formats[0];
    if (formats.size() == 1 && formats[0].format == VK_FORMAT_UNDEFINED) {
        surfaceFormat.format = VK_FORMAT_B8G8R8A8_UNORM;
        surfaceFormat.colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    } else {
        for (const auto& format : formats) {
            if (format.format == VK_FORMAT_B8G8R8A8_UNORM) {
                surfaceFormat = format;
                break;
            }
        }
    }

    // Get present modes
    uint32_t presentModeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(
        device.getPhysicalDevice(), 
        surface, 
        &presentModeCount, 
        nullptr);
    
    std::vector<VkPresentModeKHR> presentModes(presentModeCount);
    vkGetPhysicalDeviceSurfacePresentModesKHR(
        device.getPhysicalDevice(), 
        surface, 
        &presentModeCount, 
        presentModes.data());

    // Choose a present mode (prefer immediate)
    VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR;
    for (const auto& mode : presentModes) {
        if (mode == VK_PRESENT_MODE_IMMEDIATE_KHR) {
            presentMode = mode;
            break;
        }
    }

    // Create the swapchain
    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = surface;
    createInfo.minImageCount = capabilities.minImageCount;
    createInfo.imageFormat = surfaceFormat.format;
    createInfo.imageColorSpace = surfaceFormat.colorSpace;
    createInfo.imageExtent = {width, height};
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    
    // Get queue family indices
    uint32_t queueFamilyIndices[] = {
        device.getQueueFamilyIndex(VK_QUEUE_GRAPHICS_BIT),
        device.getQueueFamilyIndex(VK_QUEUE_PRESENT_BIT)
    };

    if (queueFamilyIndices[0] != queueFamilyIndices[1]) {
        createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = 2;
        createInfo.pQueueFamilyIndices = queueFamilyIndices;
    } else {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        createInfo.queueFamilyIndexCount = 0;
        createInfo.pQueueFamilyIndices = nullptr;
    }

    createInfo.preTransform = capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = presentMode;
    createInfo.clipped = VK_TRUE;

    if (vkCreateSwapchainKHR(device, &createInfo, nullptr, &swapchain) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create swapchain");
    }

    // Get the images
    uint32_t imageCount;
    vkGetSwapchainImagesKHR(device, swapchain, &imageCount, nullptr);
    
    images.resize(imageCount);
    vkGetSwapchainImagesKHR(device, swapchain, &imageCount, images.data());

    // Create image views
    views.clear();
    views.reserve(images.size());
    
    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    viewInfo.format = surfaceFormat.format;
    viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    viewInfo.subresourceRange.baseMipLevel = 0;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.baseArrayLayer = 0;
    viewInfo.subresourceRange.layerCount = 1;

    for (const auto& image : images) {
        viewInfo.image = image;
        VkImageView imageView;
        if (vkCreateImageView(device, &viewInfo, nullptr, &imageView) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create image views");
        }
        views.push_back(imageView);
    }
}

} // namespace AuraCat