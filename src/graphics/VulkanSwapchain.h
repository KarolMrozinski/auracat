#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>

namespace AuraCat {

class VulkanSwapchain {
public:
    VulkanSwapchain(vk::Device device, vk::SurfaceKHR surface);
    ~VulkanSwapchain();

    // Initialize the swapchain with required settings
    bool initialize(uint32_t width, uint32_t height);

    // Getters
    vk::SwapchainKHR getSwapchain() const { return swapchain; }
    std::vector<vk::Image> getImages() const { return images; }
    std::vector<vk::ImageView> getViews() const { return views; }

private:
    void createSwapchain(vk::SurfaceKHR surface, uint32_t width, uint32_t height);
    
    vk::Device device;
    vk::SwapchainKHR swapchain;
    std::vector<vk::Image> images;
    std::vector<vk::ImageView> views;
};

} // namespace AuraCat