#include "VulkanAccelerationStructure.h"
#include <stdexcept>

namespace AuraCat {

VulkanAccelerationStructure::VulkanAccelerationStructure(vk::Device device) 
    : device(device), blas(VK_NULL_HANDLE), tlas(VK_NULL_HANDLE) {}

VulkanAccelerationStructure::~VulkanAccelerationStructure() {
    if (blas) {
        device.destroyAccelerationStructureKHR(blas);
    }
    if (tlas) {
        device.destroyAccelerationStructureKHR(tlas);
    }
}

bool VulkanAccelerationStructure::createBottomLevel(const std::vector<vk::GeometryKHR>& geometries) {
    try {
        // Create BLAS
        VkAccelerationStructureBuildGeometryInfoKHR buildInfo{};
        buildInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
        buildInfo.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
        buildInfo.flags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;
        
        // Get the size requirements
        VkAccelerationStructureBuildSizesInfoKHR sizesInfo{};
        sizesInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;

        device.getAccelerationStructureBuildSizesKHR(
            VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,
            &buildInfo,
            nullptr,  // No geometry sizes provided
            &sizesInfo);

        // Allocate memory for the BLAS
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = sizesInfo.accelerationStructureSize;
        bufferInfo.usage = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR;
        
        VkBuffer blasBuffer;
        if (vkCreateBuffer(device, &bufferInfo, nullptr, &blasBuffer) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create BLAS buffer");
        }

        // Allocate memory for the buffer
        VkMemoryRequirements memReqs;
        vkGetBufferMemoryRequirements(device, blasBuffer, &memReqs);
        
        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memReqs.size;
        allocInfo.memoryTypeIndex = 0; // This should be properly found
        
        VkDeviceMemory memBlock;
        if (vkAllocateMemory(device, &allocInfo, nullptr, &memBlock) != VK_SUCCESS) {
            throw std::runtime_error("Failed to allocate BLAS memory");
        }
        
        vkBindBufferMemory(device, blasBuffer, memBlock, 0);

        // Create acceleration structure
        VkAccelerationStructureCreateInfoKHR createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR;
        createInfo.buffer = blasBuffer;
        createInfo.size = sizesInfo.accelerationStructureSize;
        createInfo.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;

        if (vkCreateAccelerationStructureKHR(device, &createInfo, nullptr, &blas) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create BLAS");
        }

        return true;
    } catch (const std::exception& e) {
        // Log error
        return false;
    }
}

bool VulkanAccelerationStructure::createTopLevel(uint32_t instanceCount) {
    try {
        // Create TLAS
        VkAccelerationStructureBuildGeometryInfoKHR buildInfo{};
        buildInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
        buildInfo.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
        buildInfo.flags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;

        // Get the size requirements
        VkAccelerationStructureBuildSizesInfoKHR sizesInfo{};
        sizesInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;

        device.getAccelerationStructureBuildSizesKHR(
            VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,
            &buildInfo,
            nullptr,  // No geometry sizes provided
            &sizesInfo);

        // Allocate memory for the TLAS
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = sizesInfo.accelerationStructureSize;
        bufferInfo.usage = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR;
        
        VkBuffer tlasBuffer;
        if (vkCreateBuffer(device, &bufferInfo, nullptr, &tlasBuffer) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create TLAS buffer");
        }

        // Allocate memory for the buffer
        VkMemoryRequirements memReqs;
        vkGetBufferMemoryRequirements(device, tlasBuffer, &memReqs);
        
        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memReqs.size;
        allocInfo.memoryTypeIndex = 0; // This should be properly found
        
        VkDeviceMemory memBlock;
        if (vkAllocateMemory(device, &allocInfo, nullptr, &memBlock) != VK_SUCCESS) {
            throw std::runtime_error("Failed to allocate TLAS memory");
        }
        
        vkBindBufferMemory(device, tlasBuffer, memBlock, 0);

        // Create acceleration structure
        VkAccelerationStructureCreateInfoKHR createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR;
        createInfo.buffer = tlasBuffer;
        createInfo.size = sizesInfo.accelerationStructureSize;
        createInfo.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;

        if (vkCreateAccelerationStructureKHR(device, &createInfo, nullptr, &tlas) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create TLAS");
        }

        return true;
    } catch (const std::exception& e) {
        // Log error
        return false;
    }
}

} // namespace AuraCat