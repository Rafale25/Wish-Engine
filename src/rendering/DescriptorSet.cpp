#include "Context.hpp"
#include "DescriptorSet.hpp"

DescriptorSet::~DescriptorSet() {
    const auto& device = Context::instance().getDevice();

    // vkDestroyDescriptorSetLayout(device, m_descriptorSetLayout, nullptr);
    vkDestroyDescriptorPool(device, m_descriptorPool, nullptr);
}


void DescriptorSet::create(const DescriptorSetLayout& descriptorSetLayout) {
    const Context& ctx = Context::instance();

    m_descriptorSetLayout = descriptorSetLayout.handle;

    std::vector<VkDescriptorPoolSize> poolSizes;
    for (const auto& bindingDesc : descriptorSetLayout.bindingDescs) {
        poolSizes.push_back({
            .type = bindingDesc.type,
            .descriptorCount = bindingDesc.count
        });
    }

    VkDescriptorPoolCreateInfo descPoolCI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = 1,
        .poolSizeCount = static_cast<uint32_t>(poolSizes.size()),
        .pPoolSizes = poolSizes.data()
    };

    vkCreateDescriptorPool(ctx.getDevice(), &descPoolCI, nullptr, &m_descriptorPool);

    const BindingDesc* variable = nullptr;
    for (auto& b : descriptorSetLayout.bindingDescs)
        if (b.flags & VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT) variable = &b;

    uint32_t variableDescCount{ 0 };

    if (variable != nullptr) {
        variableDescCount = variable->count;
    }

    VkDescriptorSetVariableDescriptorCountAllocateInfo variableDescCountAI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO_EXT,
        .descriptorSetCount = 1,
        .pDescriptorCounts = &variableDescCount
    };

    VkDescriptorSetAllocateInfo descSetAlloc{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .pNext = variable != nullptr ? &variableDescCountAI : nullptr,
        .descriptorPool = m_descriptorPool,
        .descriptorSetCount = 1,
        .pSetLayouts = &descriptorSetLayout.handle
    };

    vkAllocateDescriptorSets(ctx.getDevice(), &descSetAlloc, &m_descriptorSet);
}


void DescriptorSet::writeTexture(uint32_t binding, uint32_t index, VkImageView imageView) {
    VkDescriptorImageInfo imageDescriptor {
        .imageView = imageView,
        .imageLayout = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL,
    };

    VkWriteDescriptorSet writeDescSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = m_descriptorSet,
        .dstBinding = binding,
        .dstArrayElement = index,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
        .pImageInfo = &imageDescriptor
    };

    vkUpdateDescriptorSets(Context::instance().getDevice(), 1, &writeDescSet, 0, nullptr);
}

void DescriptorSet::writeSampler(uint32_t binding, uint32_t index, VkSampler sampler) {
    VkDescriptorImageInfo imageDescriptor {
        .sampler = sampler
    };

    VkWriteDescriptorSet writeDescSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = m_descriptorSet,
        .dstBinding = binding,
        .dstArrayElement = index,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER,
        .pImageInfo = &imageDescriptor
    };

    vkUpdateDescriptorSets(Context::instance().getDevice(), 1, &writeDescSet, 0, nullptr);
}

void DescriptorSet::writeCombined(uint32_t binding, uint32_t index, VkImageView imageView, VkSampler sampler) {
    VkDescriptorImageInfo imageDescriptor {
        .sampler = sampler,
        .imageView = imageView,
        .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
    };

    VkWriteDescriptorSet writeDescSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = m_descriptorSet,
        .dstBinding = binding,
        .dstArrayElement = index,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = &imageDescriptor
    };

    vkUpdateDescriptorSets(Context::instance().getDevice(), 1, &writeDescSet, 0, nullptr);
}

void DescriptorSet::bind(VkCommandBuffer cb, VkPipelineLayout pipelineLayout) {
    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout, 0, 1, &m_descriptorSet, 0, nullptr);
}
