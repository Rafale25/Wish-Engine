#pragma once

#include "Context.hpp"
#include <vulkan/vulkan_core.h>
#include <vector>

struct Texture;

struct BindingDesc {
    uint32_t binding;
    uint32_t count = 1;
    VkDescriptorType type;
    VkShaderStageFlags stages = VK_SHADER_STAGE_FRAGMENT_BIT;
    VkDescriptorBindingFlags flags = 0; //VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT | VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT;
};

struct DescriptorSetLayout {
    DescriptorSetLayout& add(BindingDesc b) {
        bindingDescs.push_back(b);
        return *this;
    }

    void build() {
        uint32_t count = bindingDescs.size();

        std::vector<VkDescriptorBindingFlags> descVariableFlags;
        for (auto& b : bindingDescs) {
            descVariableFlags.push_back(b.flags);
        }

        VkDescriptorSetLayoutBindingFlagsCreateInfo descBindingFlags{
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO,
            .bindingCount = count,
            .pBindingFlags = descVariableFlags.data()
        };

        std::vector<VkDescriptorSetLayoutBinding> descriptorSetLayoutsBindings;

        for (const auto& binding : bindingDescs) {
            VkDescriptorSetLayoutBinding descLayoutBinding{
                .binding = binding.binding,
                .descriptorType = binding.type,
                .descriptorCount = binding.count,
                .stageFlags = binding.stages
            };

            descriptorSetLayoutsBindings.push_back(descLayoutBinding);
        }

        VkDescriptorSetLayoutCreateInfo descSetLayoutCI{
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
            .pNext = &descBindingFlags,
            .bindingCount = count,
            .pBindings = descriptorSetLayoutsBindings.data()
        };

        vkCreateDescriptorSetLayout(Context::instance().getDevice(), &descSetLayoutCI, nullptr, &handle);
    }

    std::vector<BindingDesc> bindingDescs;
    VkDescriptorSetLayout handle{};
};


class DescriptorSet {
public:
    DescriptorSet() = default;
    ~DescriptorSet();

    void create(const DescriptorSetLayout& descriptorSetLayout);

    void writeTexture(uint32_t binding, uint32_t index, VkImageView imageView);
    void writeSampler(uint32_t binding, uint32_t index, VkSampler sampler);

    // int32_t addTexture(VkSampler sampler, VkImageView imageView);
    // int32_t addTexture(const Texture& texture);
    void bind(VkCommandBuffer cb, VkPipelineLayout pipelineLayout);

    VkDescriptorSetLayout getLayout() const { return m_descriptorSetLayout; }

private:
    VkDescriptorPool m_descriptorPool{ VK_NULL_HANDLE };
    VkDescriptorSetLayout m_descriptorSetLayout{ VK_NULL_HANDLE };
    VkDescriptorSet m_descriptorSet{ VK_NULL_HANDLE };
    std::vector<VkDescriptorImageInfo> m_imageDescriptors;
    // uint32_t m_binding{};
};
