#pragma once

#include <vulkan/vulkan.hpp>
#include <string>

namespace AuraCat {

class RayTracingPipeline {
public:
    RayTracingPipeline(vk::Device device);
    ~RayTracingPipeline();

    // Create ray tracing pipeline with ray generation, closest hit and miss shaders
    bool create(const std::vector<std::pair<std::string, vk::ShaderStageFlagBits>>& shaderStages);

private:
    void createDescriptorSetLayout();
    void createPipelineLayout();
    
    vk::Device device;
    vk::PipelineLayout pipelineLayout;
    vk::Pipeline rayTracingPipeline;
};

} // namespace AuraCat