#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>

namespace AuraCat {

class VulkanContext;
class VulkanDevice;
class GlobalBindlessManager;
class VulkanSwapchain;

class VulkanRenderer {
public:
    VulkanRenderer(VulkanContext& context);
    ~VulkanRenderer();

    // Initialize the renderer with dynamic rendering
    bool initialize(uint32_t width, uint32_t height);

    // Render a frame using dynamic rendering
    void renderFrame();

private:
    void createCommandBuffers();
    void createRenderPass();
    
    VulkanContext& context;
    vk::Device device;
    
    std::unique_ptr<GlobalBindlessManager> bindlessManager;
    std::unique_ptr<VulkanSwapchain> swapchain;

    // Dynamic rendering objects
    vk::RenderPass renderPass;
    std::vector<vk::CommandBuffer> commandBuffers;
};

} // namespace AuraCat