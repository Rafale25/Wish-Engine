#include "Context.hpp"
#include <vulkan/vulkan_core.h>

struct Sampler {
    void create(VkFilter minFilter, VkFilter magFilter, VkSamplerMipmapMode mipmapMode) {
        VkSamplerCreateInfo samplerCI{
            .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
            .magFilter = magFilter,
            .minFilter = minFilter,
            .mipmapMode = mipmapMode,
            .anisotropyEnable = VK_TRUE,
            .maxAnisotropy = 8.0f, // 8 is a widely supported value for max anisotropy
            .maxLod = 1.0f, // numLevels
        };

        vkCreateSampler(Context::instance().getDevice(), &samplerCI, nullptr, &this->handle);
    }

    VkSampler handle = nullptr;
};
