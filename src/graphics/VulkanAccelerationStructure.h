#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>

namespace AuraCat {

class VulkanAccelerationStructure {
public:
    VulkanAccelerationStructure(vk::Device device);
    ~VulkanAccelerationStructure();

    // Create bottom-level acceleration structure (BLAS)
    bool createBottomLevel(const std::vector<vk::GeometryKHR>& geometries);

    // Create top-level acceleration structure (TLAS)  
    bool createTopLevel(uint32_t instanceCount);

    // Get the acceleration structure handle
    vk::AccelerationStructureKHR getHandle() const { return blas; }

private:
    vk::Device device;
    vk::AccelerationStructureKHR blas;
    vk::AccelerationStructureKHR tlas;
};

} // namespace AuraCat