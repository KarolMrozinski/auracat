#ifndef EMISSIVE_LIGHT_SYSTEM_H
#define EMISSIVE_LIGHT_SYSTEM_H

#include <vulkan/vulkan.hpp>
#include <vector>
#include <memory>

namespace AuraCat {

struct EmissiveLight {
    uint32_t id;
    vk::Buffer buffer;  // Buffer containing light data (position, color, intensity)
    vk::DeviceMemory memory;
    vk::DescriptorSet descriptorSet;
    float position[3];
    float color[3]; 
    float intensity;
    bool enabled;
};

class EmissiveLightSystem {
public:
    explicit EmissiveLightSystem(vk::Device device);
    ~EmissiveLightSystem();

    bool initialize();
    void updateLights(float deltaTime);
    
    // Add a new emissive light
    uint32_t addEmissiveLight(const float* position, const float* color, float intensity);
    
    // Update existing light properties
    void setLightProperties(uint32_t id, const float* position, const float* color, float intensity);
    
    // Enable/disable a specific light 
    void enableLight(uint32_t id, bool enabled);
    
    // Get the number of active lights
    uint32_t getNumLights() const { return static_cast<uint32_t>(lights.size()); }
    
private:
    vk::Device device;
    std::vector<EmissiveLight> lights;
    vk::DescriptorPool descriptorPool;
    vk::DescriptorSetLayout descriptorSetLayout;
    vk::Buffer lightDataBuffer;  // Uniform buffer for all emissive light data
    vk::DeviceMemory lightDataMemory;
    
    bool createDescriptorSetLayout();
    void destroyDescriptorSetLayout();
    bool createLightBuffer();
    void destroyLightBuffer();
    bool allocateDescriptorSets();
    void updateLightBuffer();
};

} // namespace AuraCat

#endif // EMISSIVE_LIGHT_SYSTEM_H