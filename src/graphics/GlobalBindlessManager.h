#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>
#include <unordered_map>

namespace AuraCat {

// Forward declarations for resource types we'll use in bindless system
class Texture;
class Buffer;

class GlobalBindlessManager {
public:
    GlobalBindlessManager(vk::Device device);
    ~GlobalBindlessManager();

    // Initialize the bindless system
    bool initialize();

    // Add a texture to the bindless array
    uint32_t addTexture(const Texture& texture);

    // Add a buffer to the bindless array  
    uint32_t addBuffer(const Buffer& buffer);

    // Get descriptor set for textures
    vk::DescriptorSet getTextureDescriptorSet() const { return textureDescriptorSet; }

    // Get descriptor set for buffers
    vk::DescriptorSet getBufferDescriptorSet() const { return bufferDescriptorSet; }

private:
    void createBindlessDescriptorSets();

    vk::Device device;
    
    // Bindless descriptor sets
    vk::DescriptorPool descriptorPool;
    vk::DescriptorSet textureDescriptorSet;
    vk::DescriptorSet bufferDescriptorSet;

    // Storage for bindless resources (would be implemented in later phases)
    std::vector<vk::ImageView> textureViews;
    std::vector<vk::BufferView> bufferViews;
};

} // namespace AuraCat