#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>

namespace AuraCat {

class WaterSimulation {
public:
    WaterSimulation(vk::Device device);
    ~WaterSimulation();

    // Initialize the water simulation system 
    bool initialize();
    
    // Update water using FFT and SWE
    void updateWater(float deltaTime);
    
    // Apply wind forces to water surface
    void applyWindForce(const std::vector<float>& wind);

private:
    vk::Device device;
    
    // Buffers for water simulation data  
    vk::Buffer heightFieldBuffer;      // For FFT-based wave simulation
    vk::Buffer velocityFieldBuffer;    // For SWE 
    vk::Buffer normalMapBuffer;        // Normal vectors for rendering
    
    // Simulation parameters
    float waveAmplitude = 1.0f;
    float windSpeed = 5.0f;
};

} // namespace AuraCat