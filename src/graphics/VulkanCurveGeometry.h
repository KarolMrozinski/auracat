#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>

namespace AuraCat {

class VulkanCurveGeometry {
public:
    VulkanCurveGeometry(vk::Device device);
    ~VulkanCurveGeometry();

    // Create curve geometry for BLAS
    bool createCurveGeometry(const std::vector<vk::GeometryKHR>& curves);

private:
    vk::Device device;
    
    // Curve-specific acceleration structure handle
    vk::AccelerationStructureKHR curveBlas;
};

} // namespace AuraCat