#include "Buffer.hpp"
#include "Context.hpp"
#include "Logger.hpp"
#include <cstring>

void Buffer::create(VkDeviceSize size, VkBufferUsageFlags bufferUsage, VmaMemoryUsage vmaUsage) {
    assert(buffer == VK_NULL_HANDLE);

    const auto& ctx = Context::instance();

    VkBufferCreateInfo bufferCI{
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size,
        .usage = bufferUsage | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT
    };

    VmaAllocationCreateInfo bufferAllocCI{
        .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT
            //    | VMA_ALLOCATION_CREATE_HOST_ACCESS_ALLOW_TRANSFER_INSTEAD_BIT
               | VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .usage = vmaUsage
    };

    vmaCreateBuffer(
        ctx.getVmaAllocator(),
        &bufferCI, &bufferAllocCI,
        &buffer,
        &allocation,
        &allocationInfo);

    VkBufferDeviceAddressInfo uBufferBdaInfo{
        .sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
        .buffer = buffer
    };
    deviceAddress = vkGetBufferDeviceAddress(ctx.getDevice(), &uBufferBdaInfo);
}

void Buffer::upload(const void *data, size_t size, size_t offset) {
    assert(allocationInfo.pMappedData != nullptr  && "Buffer is not host-mapped, was it created with HOST_ACCESS_* flags?");
    memcpy(static_cast<char*>(allocationInfo.pMappedData) + offset, data, size);
}

void Buffer::destroy() {
    if (buffer == VK_NULL_HANDLE)
        return;

    logD("Buffer destroy");

    const auto& ctx = Context::instance();

    // vkDeviceWaitIdle(ctx.getDevice());
    vmaDestroyBuffer(
        ctx.getVmaAllocator(),
        buffer,
        allocation);

    buffer = VK_NULL_HANDLE;
    allocation = VK_NULL_HANDLE;
    allocationInfo = {};
    deviceAddress = 0;
}

VkDeviceSize Buffer::size() const {
    return allocationInfo.size;
}
