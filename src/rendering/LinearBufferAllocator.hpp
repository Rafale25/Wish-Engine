#pragma once

#include "Buffer.hpp"
#include "Logger.hpp"

struct LinearBufferSlot {
    VkBuffer buffer{ VK_NULL_HANDLE };
    uint32_t offset{};
    uint32_t size{};
};

class LinearBufferAllocator {
public:
    LinearBufferAllocator() = default;
    ~LinearBufferAllocator() = default;

    void create(VkDeviceSize size, VkBufferUsageFlags usage) {
        m_buffer.create(size, usage);
    }

    // template<T>
    LinearBufferSlot allocate(const void* data, uint32_t size) {
        if (m_buffer.buffer == VK_NULL_HANDLE) {
            logE("Buffer not created!");
            abort();
        }

        if (m_offset + size > m_buffer.size()) {
            logE("Cannot allocate more than {} bytes", m_buffer.size());
            abort();
        }

        m_buffer.upload(data, size, m_offset);

        LinearBufferSlot slot;
        slot.buffer = m_buffer.buffer;
        slot.offset = m_offset;
        slot.size = size;

        m_offset += size;

        return slot;
    }

    void reset() {
        m_offset = 0;
    }

private:
    Buffer m_buffer{};
    VkDeviceSize m_offset{0};
};
