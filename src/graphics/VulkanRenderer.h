#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>

namespace AuraCat {

class VulkanContext;
class VulkanDevice;
class GlobalBindlessManager;
class VulkanSwapchain;
class VulkanAccelerationStructure;
class RayTracingPipeline;
class RestirGI;
class VulkanCurveGeometry;
class MarschnerShader;
class FurSimulation;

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
    std::unique_ptr<VulkanAccelerationStructure> accelerationStructures;
    std::unique_ptr<RayTracingPipeline> rayTracingPipeline;
    std::unique_ptr<RestirGI> restirGI;
    std::unique_ptr<VulkanCurveGeometry> curveGeometry;
    std::unique_ptr<MarschnerShader> marschnerShader;
    std::unique_ptr<FurSimulation> furSimulation;
    std::unique_ptr<WaterSimulation> waterSimulation;
    std::unique_ptr<WaterOptics> waterOptics;
    std::unique_ptr<WeatherController> weatherController;
    std::unique_ptr<EmissiveLightSystem> emissiveLightSystem;
    std::unique_ptr<LightningInteraction> lightningInteraction;

    // Dynamic rendering objects
    vk::RenderPass renderPass;
    std::vector<vk::CommandBuffer> commandBuffers;
};

} // namespace AuraCat