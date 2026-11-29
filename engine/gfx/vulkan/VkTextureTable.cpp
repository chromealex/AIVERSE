// Bindless sampled-texture tables for the Vulkan backend (RT material shading, stage rt/materials).
// One descriptor set per table: set = 1, binding = 0, COMBINED_IMAGE_SAMPLER[capacity] with
// PARTIALLY_BOUND | UPDATE_AFTER_BIND | UPDATE_UNUSED_WHILE_PENDING, so entries that no in-flight
// shader reads can be rewritten without a new set. Requires the VK_EXT_descriptor_indexing subset
// enabled in GfxVulkan.cpp pickDevice(); without it textureTableCaps().supported is false and every
// call here fails (the RT path must then stay off; no silent fallback).
#include "VkDevice.h"

#include <algorithm>
#include <vector>

namespace aiverse::gfx::vk {

TextureTableCaps VulkanDevice::textureTableCaps() const {
    TextureTableCaps caps;
    if (!device_ || !healthy_) { caps.reason = "Vulkan device unavailable"; return caps; }
    if (!descriptorIndexing_ || !maxTableTextures_) {
        caps.reason = "VK_EXT_descriptor_indexing (runtime array, partially bound, update-after-bind) unavailable";
        return caps;
    }
    if (!supportsCompute()) { caps.reason = "Vulkan compute unavailable"; return caps; }
    caps.supported = true;
    caps.maxTextures = maxTableTextures_;
    caps.reason = "";
    return caps;
}

VkDescriptorSetLayout VulkanDevice::createTextureTableLayout(uint32_t capacity) {
    if (!descriptorIndexing_ || !capacity || capacity > maxTableTextures_) return VK_NULL_HANDLE;
    VkDescriptorSetLayoutBinding binding{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, capacity,
                                         VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
    const VkDescriptorBindingFlagsEXT flags = VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT_EXT |
                                              VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT_EXT |
                                              VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT_EXT;
    auto bindingFlags = vkStruct<VkDescriptorSetLayoutBindingFlagsCreateInfoEXT>(
        VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO_EXT);
    bindingFlags.bindingCount = 1;
    bindingFlags.pBindingFlags = &flags;
    auto li = vkStruct<VkDescriptorSetLayoutCreateInfo>(VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO);
    li.pNext = &bindingFlags;
    li.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT_EXT;
    li.bindingCount = 1;
    li.pBindings = &binding;
    VkDescriptorSetLayout layout = VK_NULL_HANDLE;
    if (vkCreateDescriptorSetLayout(device_, &li, nullptr, &layout) != VK_SUCCESS) return VK_NULL_HANDLE;
    return layout;
}

TextureTableHandle VulkanDevice::createTextureTable(uint32_t capacity, const char* label) {
    (void)label;
    const auto caps = textureTableCaps();
    if (!caps.supported || !capacity || capacity > caps.maxTextures) {
        error_ = caps.supported ? "Vulkan: texture table capacity exceeds device limit" : caps.reason;
        return {};
    }
    VTextureTable table;
    table.capacity = capacity;
    table.layout = createTextureTableLayout(capacity);
    if (!table.layout) { error_ = "Vulkan: texture table layout creation failed"; return {}; }
    VkDescriptorPoolSize size{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, capacity};
    auto pi = vkStruct<VkDescriptorPoolCreateInfo>(VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO);
    pi.flags = VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT_EXT;
    pi.maxSets = 1;
    pi.poolSizeCount = 1;
    pi.pPoolSizes = &size;
    if (vkCreateDescriptorPool(device_, &pi, nullptr, &table.pool) != VK_SUCCESS) {
        vkDestroyDescriptorSetLayout(device_, table.layout, nullptr);
        error_ = "Vulkan: texture table pool allocation failed";
        return {};
    }
    auto ai = vkStruct<VkDescriptorSetAllocateInfo>(VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO);
    ai.descriptorPool = table.pool;
    ai.descriptorSetCount = 1;
    ai.pSetLayouts = &table.layout;
    if (vkAllocateDescriptorSets(device_, &ai, &table.set) != VK_SUCCESS) {
        vkDestroyDescriptorPool(device_, table.pool, nullptr);
        vkDestroyDescriptorSetLayout(device_, table.layout, nullptr);
        error_ = "Vulkan: texture table set allocation failed";
        return {};
    }
    error_.clear();
    return {textureTables_.add(table)};
}

bool VulkanDevice::writeTextureTable(TextureTableHandle handle, uint32_t first, const TextureHandle* textures,
                                     uint32_t count) {
    const VTextureTable* table = textureTables_.get(handle.id);
    if (!table || (count && !textures) || first > table->capacity || count > table->capacity - first) {
        error_ = "Vulkan: invalid texture table write";
        return false;
    }
    std::vector<VkDescriptorImageInfo> images;
    std::vector<VkWriteDescriptorSet> writes;
    images.reserve(count);
    writes.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        // Invalid handle: the device dummy texture, so a stale index never reads a destroyed view
        // (RtMaterialTable stores kRtNoTexture for absent textures; the shader skips those).
        const VTexture* t = textures[i].valid() ? textures_.get(textures[i].id) : &dummy_;
        if (!t || !t->view || !t->sampler || t->depth || t->samples != 1 ||
            t->dimension != TextureDimension::Texture2D) {
            error_ = "Vulkan: texture table entries must be single-sampled 2D colour textures";
            return false;
        }
        images.push_back({t->sampler, t->view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL});
    }
    for (uint32_t i = 0; i < count; ++i) {
        auto w = vkStruct<VkWriteDescriptorSet>(VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET);
        w.dstSet = table->set;
        w.dstBinding = 0;
        w.dstArrayElement = first + i;
        w.descriptorCount = 1;
        w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        w.pImageInfo = &images[i];
        writes.push_back(w);
    }
    if (!writes.empty()) vkUpdateDescriptorSets(device_, uint32_t(writes.size()), writes.data(), 0, nullptr);
    error_.clear();
    return true;
}

void VulkanDevice::destroyTextureTable(TextureTableHandle handle) {
    const VTextureTable* table = textureTables_.get(handle.id);
    if (!table) return;
    if (computeTable_ == handle.id) computeTable_ = 0;
    const VTextureTable disposed = *table;
    textureTables_.remove(handle.id);
    deferDestroy([this, disposed]() {
        if (disposed.pool) vkDestroyDescriptorPool(device_, disposed.pool, nullptr);
        if (disposed.layout) vkDestroyDescriptorSetLayout(device_, disposed.layout, nullptr);
    });
}

bool VulkanDevice::bindComputeTextureTable(TextureTableHandle handle) {
    const VCompute* compute = computes_.get(activeComputeId_);
    const VTextureTable* table = textureTables_.get(handle.id);
    if (!compute || !table || !compute->tableCapacity || compute->tableCapacity != table->capacity) {
        computeStateValid_ = false;
        error_ = "Vulkan: texture table requires an active compute pipeline with the same table capacity";
        return false;
    }
    computeTable_ = handle.id;
    return true;
}

} // namespace aiverse::gfx::vk
