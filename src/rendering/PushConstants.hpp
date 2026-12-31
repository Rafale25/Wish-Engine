#pragma once

#include <vulkan/vulkan_core.h>

class PushConstants {
public:
    PushConstants(const VkCommandBuffer cb): m_cb(cb) {}
    PushConstants& add(const void* data, uint32_t size);
    void push(VkPipelineLayout pl, VkShaderStageFlags stages = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT);

private:
    VkCommandBuffer m_cb{};
    uint32_t m_size{0};
    uint8_t m_data[128] = {};
};
