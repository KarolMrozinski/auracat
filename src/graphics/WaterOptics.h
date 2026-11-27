#pragma once

#include <vulkan/vulkan.hpp>

namespace AuraCat {

class WaterOptics {
public:
    WaterOptics(vk::Device device);
    ~WaterOptics();

    // Initialize water optics system for ray tracing
    bool initialize();
    
    // Compute refraction and reflection for water surface
    void computeWaterOptics(float ior, float fresnelFactor);

private:
    vk::Device device;
    
    // Shader modules (would be implemented in later phases)
    vk::ShaderModule waterRaygenShader;
    vk::ShaderModule waterClosestHitShader;
    vk::ShaderModule waterMissShader;
};

} // namespace AuraCat