#include "LightningInteraction.h"
#include "VulkanContext.h"

namespace AuraCat {

LightningInteraction::LightningInteraction(vk::Device device) : device(device) {}

LightningInteraction::~LightningInteraction() {
    destroyLightningBuffer();
}

bool LightningInteraction::initialize() {
    if (!createLightningBuffer()) {
        return false;
    }
    
    return true;
}

void LightningInteraction::applyLightningEffects(float deltaTime) {
    // Update active lightning strikes
    for (auto& strike : strikes) {
        if (strike.active) {
            strike.duration -= deltaTime;
            if (strike.duration <= 0.0f) {
                strike.active = false;
            }
        }
    }
    
    // In a real implementation, this would update the GPU buffers and dispatch compute shaders
    // for lightning effects on surfaces and fur
}

uint32_t LightningInteraction::addLightningStrike(const float* position, float intensity, float radius, float duration) {
    LightningStrike strike{};
    strike.id = static_cast<uint32_t>(strikes.size());
    
    // Copy strike properties
    for (int i = 0; i < 3; ++i) {
        strike.position[i] = position[i];
    }
    strike.intensity = intensity;
    strike.radius = radius;
    strike.duration = duration;
    strike.active = true;
    
    strikes.push_back(strike);
    
    return strike.id;
}

void LightningInteraction::setLightningProperties(uint32_t id, const float* position, float intensity, float radius, float duration) {
    if (id >= strikes.size()) return;
    
    auto& strike = strikes[id];
    for (int i = 0; i < 3; ++i) {
        strike.position[i] = position[i];
    }
    strike.intensity = intensity;
    strike.radius = radius;
    strike.duration = duration;
}

void LightningInteraction::removeLightningStrike(uint32_t id) {
    if (id >= strikes.size()) return;
    
    // In a real implementation, we might want to keep the vector sorted or use a different approach
    // For now just mark as inactive
    strikes[id].active = false;
}

bool LightningInteraction::createLightningBuffer() {
    // Create buffer for lightning data
    VkDeviceSize bufferSize = sizeof(float) * 6 * 1024; // Up to 1024 strikes, each with vec3 pos + float intensity + radius
    
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = bufferSize;
    bufferInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    
    if (vkCreateBuffer(device, &bufferInfo, nullptr, &lightningDataBuffer) != VK_SUCCESS) {
        return false;
    }
    
    // Allocate memory for the buffer
    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(device, lightningDataBuffer, &memRequirements);
    
    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = VulkanContext::findMemoryType(
        device, memRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    
    if (vkAllocateMemory(device, &allocInfo, nullptr, &lightningDataMemory) != VK_SUCCESS) {
        vkDestroyBuffer(device, lightningDataBuffer, nullptr);
        return false;
    }
    
    // Bind memory to buffer
    vkBindBufferMemory(device, lightningDataBuffer, lightningDataMemory, 0);
    
    return true;
}

void LightningInteraction::destroyLightningBuffer() {
    if (lightningDataMemory) {
        vkFreeMemory(device, lightningDataMemory, nullptr);
        lightningDataMemory = VK_NULL_HANDLE;
    }
    
    if (lightningDataBuffer) {
        vkDestroyBuffer(device, lightningDataBuffer, nullptr);
        lightningDataBuffer = VK_NULL_HANDLE;
    }
}

} // namespace AuraCat