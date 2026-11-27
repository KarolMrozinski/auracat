#pragma once

#include <vulkan/vulkan.hpp>

namespace AuraCat {

class MarschnerShader {
public:
    MarschnerShader(vk::Device device);
    ~MarschnerShader();

    // Initialize the shader system for fur lighting
    bool initialize();
    
    // Calculate fur reflection and transmission based on Marschner model
    void calculateFurLighting(float incidentAngle, float viewAngle, 
                              float roughness, float density);

private:
    vk::Device device;
    
    // Shader program handles (would be implemented in later phases)
    vk::ShaderModule furVertexShader;
    vk::ShaderModule furFragmentShader;
};

} // namespace AuraCat