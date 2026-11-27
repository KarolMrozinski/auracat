#pragma once

#include <vulkan/vulkan.hpp>

namespace AuraCat {

class RestirGI {
public:
    RestirGI(vk::Device device);
    ~RestirGI();

    // Initialize ReSTIR GI system 
    bool initialize();
    
    // Update the reservoirs based on current frame
    void updateReservoirs();
    
    // Apply temporal and spatial denoising
    void applyDenoising();

private:
    vk::Device device;
    
    // Buffers for storing reservoir data
    vk::Buffer reservoirBuffer;
    vk::Buffer historyBuffer; 
};

} // namespace AuraCat