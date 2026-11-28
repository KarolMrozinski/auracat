#ifndef LIGHTNING_INTERACTION_H
#define LIGHTNING_INTERACTION_H

#include <vulkan/vulkan.hpp>
#include <vector>
#include <memory>

namespace AuraCat {

struct LightningStrike {
    uint32_t id;
    float position[3];
    float intensity;  // How strong the lightning is
    float radius;     // Radius of the lightning effect
    float duration;   // Duration in seconds
    bool active;
};

class LightningInteraction {
public:
    explicit LightningInteraction(vk::Device device);
    ~LightningInteraction();

    bool initialize();
    void applyLightningEffects(float deltaTime);
    
    // Add a new lightning strike at position
    uint32_t addLightningStrike(const float* position, float intensity, float radius, float duration);
    
    // Update lightning properties 
    void setLightningProperties(uint32_t id, const float* position, float intensity, float radius, float duration);
    
    // Remove a lightning strike
    void removeLightningStrike(uint32_t id);
    
private:
    vk::Device device;
    std::vector<LightningStrike> strikes;
    vk::Buffer lightningDataBuffer;  // Buffer containing all lightning data for shaders
    vk::DeviceMemory lightningDataMemory;
    
    bool createLightningBuffer();
    void destroyLightningBuffer();
};

} // namespace AuraCat

#endif // LIGHTNING_INTERACTION_H