#include "PushConstants.hpp"
#include "Logger.hpp"
#include <cstdint>

// TODO: alignment is 8 bytes, do if we push a 4 byte var before an 8 byte one
// the aligmnent will break
PushConstants& PushConstants::add(const void* data, uint32_t size) {
    if (m_size + size > 128) {
        logE("PushConstant add make the size exceed 128 bytes: {} -> {}", m_size, m_size + size);
        abort();
    }

    std::memcpy(&m_data[m_size], data, size);
    m_size += size;

    return *this;
}

void PushConstants::push(VkPipelineLayout pl, VkShaderStageFlags stages) {
    if (m_size == 0) {
        logE("PushConstant push of size 0, nothing added!");
        abort();
    }

    vkCmdPushConstants( m_cb, pl, stages, 0, m_size, &m_data);
}
