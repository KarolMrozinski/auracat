#include "GlobalBindlessManager.h"
#include <stdexcept>

namespace AuraCat {

GlobalBindlessManager::GlobalBindlessManager(vk::Device device) : device(device) {}

GlobalBindlessManager::~GlobalBindlessManager() {
    if (descriptorPool) {
        device.destroyDescriptorPool(descriptorPool);
    }
}

bool GlobalBindlessManager::initialize() {
    try {
        createBindlessDescriptorSets();
        return true;
    } catch (const std::exception& e) {
        // Log error
        return false;
    }
}

void GlobalBindlessManager::createBindlessDescriptorSets() {
    VkDescriptorPoolSize poolSizes[2];
    poolSizes[0].type = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE; 
    poolSizes[0].descriptorCount = 1000; // Adjust as needed
    
    poolSizes[1].type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    poolSizes[1].descriptorCount = 1000; // Adjust as needed

    VkDescriptorPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    poolInfo.poolSizeCount = 2;
    poolInfo.pPoolSizes = poolSizes;
    poolInfo.maxSets = 2; // For textures and buffers

    if (vkCreateDescriptorPool(device, &poolInfo, nullptr, &descriptorPool) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create descriptor pool");
    }

    VkDescriptorSetLayoutBinding binding[2];
    
    // Texture binding
    binding[0].binding = 0;
    binding[0].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
    binding[0].descriptorCount = 1000;
    binding[0].stageFlags = VK_SHADER_STAGE_MESH_BIT_EXT | VK_SHADER_STAGE_FRAGMENT_BIT;

    // Buffer binding  
    binding[1].binding = 1;
    binding[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    binding[1].descriptorCount = 1000;
    binding[1].stageFlags = VK_SHADER_STAGE_MESH_BIT_EXT | VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = 2;
    layoutInfo.pBindings = binding;

    VkDescriptorSetLayout descriptorSetLayout;
    if (vkCreateDescriptorSetLayout(device, &layoutInfo, nullptr, &descriptorSetLayout) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create descriptor set layout");
    }

    // Allocate descriptor sets
    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool = descriptorPool;
    allocInfo.descriptorSetCount = 2;
    allocInfo.pSetLayouts = &descriptorSetLayout;

    std::vector<VkDescriptorSet> descriptorSets(2);
    
    if (vkAllocateDescriptorSets(device, &allocInfo, descriptorSets.data()) != VK_SUCCESS) {
        throw std::runtime_error("Failed to allocate descriptor sets");
    }

    // Store the allocated descriptors
    textureDescriptorSet = descriptorSets[0];
    bufferDescriptorSet = descriptorSets[1];

    vkDestroyDescriptorSetLayout(device, descriptorSetLayout, nullptr);
}

uint32_t GlobalBindlessManager::addTexture(const Texture& texture) {
    // This would actually add a resource to our arrays in later implementations
    return static_cast<uint32_t>(textureViews.size());
}

uint32_t GlobalBindlessManager::addBuffer(const Buffer& buffer) {
    // This would actually add a resource to our arrays in later implementations  
    return static_cast<uint32_t>(bufferViews.size());
}

} // namespace AuraCat