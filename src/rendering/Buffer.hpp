#pragma once

#include <vulkan/vulkan_core.h>
#include <vk_mem_alloc.h>

class Buffer {
public:
    Buffer() = default;
    // ~Buffer() { };
    ~Buffer() { destroy(); };

    void create(VkDeviceSize size, VkBufferUsageFlags bufferUsage, VmaMemoryUsage vmaUsage = VMA_MEMORY_USAGE_AUTO);
    void upload(const void *data, size_t size, size_t offset=0);
    VkDeviceSize size() const;
    void* getMappedPtr() const { return allocationInfo.pMappedData; }

private:
    void destroy();

public:
    VkBuffer buffer{ VK_NULL_HANDLE };
    VmaAllocation allocation{ VK_NULL_HANDLE };
    VmaAllocationInfo allocationInfo{};
    VkDeviceAddress deviceAddress{};
};
