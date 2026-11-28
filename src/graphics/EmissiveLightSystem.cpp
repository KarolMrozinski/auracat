#include "EmissiveLightSystem.h"
#include "VulkanContext.h"

namespace AuraCat {

EmissiveLightSystem::EmissiveLightSystem(vk::Device device) : device(device) {}

EmissiveLightSystem::~EmissiveLightSystem() {
    destroyLightBuffer();
    destroyDescriptorSetLayout();
}

bool EmissiveLightSystem::initialize() {
    if (!createDescriptorSetLayout()) {
        return false;
    }
    
    if (!createLightBuffer()) {
        return false;
    }
    
    if (!allocateDescriptorSets()) {
        return false;
    }
    
    return true;
}

void EmissiveLightSystem::updateLights(float deltaTime) {
    updateLightBuffer();
}

uint32_t EmissiveLightSystem::addEmissiveLight(const float* position, const float* color, float intensity) {
    EmissiveLight light{};
    light.id = static_cast<uint32_t>(lights.size());
    
    // Copy light properties
    for (int i = 0; i < 3; ++i) {
        light.position[i] = position[i];
        light.color[i] = color[i];
    }
    light.intensity = intensity;
    light.enabled = true;
    
    lights.push_back(light);
    
    return light.id;
}

void EmissiveLightSystem::setLightProperties(uint32_t id, const float* position, const float* color, float intensity) {
    if (id >= lights.size()) return;
    
    auto& light = lights[id];
    for (int i = 0; i < 3; ++i) {
        light.position[i] = position[i];
        light.color[i] = color[i];
    }
    light.intensity = intensity;
}

void EmissiveLightSystem::enableLight(uint32_t id, bool enabled) {
    if (id >= lights.size()) return;
    
    lights[id].enabled = enabled;
}

bool EmissiveLightSystem::createDescriptorSetLayout() {
    VkDescriptorSetLayoutBinding binding{};
    binding.binding = 0; // Binding point for emissive light data
    binding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    binding.descriptorCount = 1;
    binding.stageFlags = VK_SHADER_STAGE_RAYGEN_BIT_KHR | VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR;
    
    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = 1;
    layoutInfo.pBindings = &binding;
    
    if (vkCreateDescriptorSetLayout(device, &layoutInfo, nullptr, &descriptorSetLayout) != VK_SUCCESS) {
        return false;
    }
    
    return true;
}

void EmissiveLightSystem::destroyDescriptorSetLayout() {
    if (descriptorSetLayout) {
        vkDestroyDescriptorSetLayout(device, descriptorSetLayout, nullptr);
        descriptorSetLayout = VK_NULL_HANDLE;
    }
}

bool EmissiveLightSystem::createLightBuffer() {
    // Create buffer for all emissive light data
    VkDeviceSize bufferSize = sizeof(float) * 4 * 1024; // Up to 1024 lights, each with vec4 (pos + intensity)
    
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = bufferSize;
    bufferInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    
    if (vkCreateBuffer(device, &bufferInfo, nullptr, &lightDataBuffer) != VK_SUCCESS) {
        return false;
    }
    
    // Allocate memory for the buffer
    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(device, lightDataBuffer, &memRequirements);
    
    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = VulkanContext::findMemoryType(
        device, memRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    
    if (vkAllocateMemory(device, &allocInfo, nullptr, &lightDataMemory) != VK_SUCCESS) {
        vkDestroyBuffer(device, lightDataBuffer, nullptr);
        return false;
    }
    
    // Bind memory to buffer
    vkBindBufferMemory(device, lightDataBuffer, lightDataMemory, 0);
    
    return true;
}

void EmissiveLightSystem::destroyLightBuffer() {
    if (lightDataMemory) {
        vkFreeMemory(device, lightDataMemory, nullptr);
        lightDataMemory = VK_NULL_HANDLE;
    }
    
    if (lightDataBuffer) {
        vkDestroyBuffer(device, lightDataBuffer, nullptr);
        lightDataBuffer = VK_NULL_HANDLE;
    }
}

bool EmissiveLightSystem::allocateDescriptorSets() {
    VkDescriptorPoolSize poolSize{};
    poolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    poolSize.descriptorCount = static_cast<uint32_t>(lights.size());
    
    VkDescriptorPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    poolInfo.poolSizeCount = 1;
    poolInfo.pPoolSizes = &poolSize;
    poolInfo.maxSets = static_cast<uint32_t>(lights.size());
    
    if (vkCreateDescriptorPool(device, &poolInfo, nullptr, &descriptorPool) != VK_SUCCESS) {
        return false;
    }
    
    // Create descriptor sets
    std::vector<VkDescriptorSetLayout> setLayouts(lights.size(), descriptorSetLayout);
    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool = descriptorPool;
    allocInfo.descriptorSetCount = static_cast<uint32_t>(setLayouts.size());
    allocInfo.pSetLayouts = setLayouts.data();
    
    lights.resize(lights.size()); // Resize to match the number of descriptors
    
    if (vkAllocateDescriptorSets(device, &allocInfo, reinterpret_cast<VkDescriptorSet*>(lights.data())) != VK_SUCCESS) {
        return false;
    }
    
    // Update descriptor sets with buffer info
    for (size_t i = 0; i < lights.size(); ++i) {
        VkWriteDescriptorSet write{};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.dstSet = static_cast<VkDescriptorSet>(lights[i].descriptorSet);
        write.dstBinding = 0;
        write.dstArrayElement = 0;
        write.descriptorCount = 1;
        write.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        write.pBufferInfo = &(VkDescriptorBufferInfo){lightDataBuffer, 0, sizeof(float) * 4}; // One light's data
        
        vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
    }
    
    return true;
}

void EmissiveLightSystem::updateLightBuffer() {
    if (lights.empty()) return;
    
    void* mappedMemory;
    VkResult result = vkMapMemory(device, lightDataMemory, 0, VK_WHOLE_SIZE, 0, &mappedMemory);
    if (result != VK_SUCCESS) return;
    
    // Copy all light data to the buffer
    float* dst = static_cast<float*>(mappedMemory);
    
    for (const auto& light : lights) {
        if (light.enabled) {
            for (int i = 0; i < 3; ++i) {
                *dst++ = light.position[i];
            }
            *dst++ = light.intensity;
            
            for (int i = 0; i < 3; ++i) {
                *dst++ = light.color[i];
            }
        } else {
            // Disabled lights use zero values
            for (int i = 0; i < 7; ++i) {
                *dst++ = 0.0f;
            }
        }
    }
    
    vkUnmapMemory(device, lightDataMemory);
}

} // namespace AuraCat