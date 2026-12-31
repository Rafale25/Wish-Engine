#pragma once

#include <vulkan/vulkan_core.h>
#include "Context.hpp"
#include "Buffer.hpp"
#include <array>

class UniformBuffer {
public:
    UniformBuffer() = default;
    ~UniformBuffer();

    void create(VkDeviceSize size);
    void upload(const void* data, size_t size);
    void pushConstant(VkPipelineLayout pipelineLayout, VkShaderStageFlagBits shaderStages) const;
    VkDeviceAddress getAddress() const;
    void destroy();

private:
    std::array<Buffer, Context::maxFramesInFlight> m_shaderDataBuffers;
};
