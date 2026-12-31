#pragma once

#include <vulkan/vulkan_core.h>
#include <vk_mem_alloc.h>

// struct TextureCI {
//     VkFormat format;
//     uint32_t width;
//     uint32_t height;
//     VkImageUsageFlags imageUsageFlags;
//     VkImageAspectFlags viewAspectMask;
// };

struct Texture {
    void create(VkFormat format, uint32_t width, uint32_t height, VkImageUsageFlags imageUsageFlags, VkImageAspectFlags viewAspectMask, uint32_t layerCount = 1, VkImageViewType viewType = VK_IMAGE_VIEW_TYPE_2D);
    void createCubemap(VkFormat format, uint32_t width, uint32_t height, VkImageUsageFlags imageUsageFlags, VkImageAspectFlags viewAspectMask);
    void createFromFile(const char* path);
    void createFromFileCubemap(const char* path[6]);
    void createSampler(VkFilter minFilter=VK_FILTER_LINEAR, VkFilter magFilter=VK_FILTER_LINEAR, VkSamplerMipmapMode mipmapMode=VK_SAMPLER_MIPMAP_MODE_LINEAR);

    void destroy();

    VmaAllocation allocation = nullptr;
    VkImage image = nullptr;
    VkImageCreateInfo imageCI{};
    VkImageView imageView = nullptr;
    VkImageViewCreateInfo imageViewCI{};
    VkSampler sampler = nullptr;
};
