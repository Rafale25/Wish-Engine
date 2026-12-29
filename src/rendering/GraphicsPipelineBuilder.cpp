#include "GraphicsPipelineBuilder.hpp"
#include "Context.hpp"
#include "Logger.hpp"
#include <slang.h>
#include <slang-com-ptr.h>
#include <filesystem>

static inline void chk(VkResult result) {
	if (result != VK_SUCCESS) {
        logE("Vulkan call returned an error: {}", static_cast<int32_t>(result));
		exit(result);
	}
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setShaders(const char* moduleName, const char* path) {
    m_moduleName = std::string(moduleName);
    m_shaderPath = std::string(path);
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::addColorAttachmentFormat(VkFormat format) {
    m_colorAttachmentFormats.push_back(format);
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setDepthAttachmentFormat(VkFormat format) {
    m_depthAttachmentFormat = format;
    return *this;
}


GraphicsPipelineBuilder& GraphicsPipelineBuilder::addVertexBinding(uint32_t binding, uint32_t stride) {
    m_vertexInputBinding.binding = binding;
    m_vertexInputBinding.stride = stride;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::addVertexAttribute(uint32_t location, uint32_t binding, VkFormat format, uint32_t offset) {
    m_vertexAttributes.push_back({location, binding, format, offset});
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::addDescriptorLayout(VkDescriptorSetLayout descriptorSetLayout) {
    m_descriptorSetLayout = descriptorSetLayout;
    return *this;
}


GraphicsPipelineBuilder& GraphicsPipelineBuilder::setTopology(VkPrimitiveTopology topology) {
    m_topology = topology;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setPolygonMode(VkPolygonMode polygonMode) {
    m_polygonMode = polygonMode;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setCullMode(VkCullModeFlags flags) {
    m_cullMode = flags;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setFrontFace(VkFrontFace orientation) {
    m_frontFace = orientation;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setDepthCompareOp(VkCompareOp op) {
    m_compareOp = op;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setDepthTest(VkBool32 enabled) {
    m_depthTestEnabled = enabled;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setDepthWrite(VkBool32 enabled) {
    m_depthWriteEnabled = enabled;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::setColorWriteMask(VkColorComponentFlags flags) {
    m_colorWriteMask = flags;
    return *this;
}

GraphicsPipelineBuilder& GraphicsPipelineBuilder::addDynamic(VkDynamicState dynamicState) {
   auto it = std::find(m_dynamicStates.begin(), m_dynamicStates.end(), dynamicState);
    if (it == m_dynamicStates.end()) {
        m_dynamicStates.push_back(dynamicState);
    } else {
        // LogErr("dynamicState {dynamicState} already added")
    }
    return *this;
}

Pipeline GraphicsPipelineBuilder::build() {
    const Context& ctx = Context::instance();

    if (!std::filesystem::exists(m_shaderPath.c_str())) {
        logE("{} does not exist!", m_shaderPath);
        exit(-1);
    }

    Slang::ComPtr<slang::IBlob> diag;
    Slang::ComPtr<slang::IModule> slangModule{
        ctx.getSlangSession()->loadModuleFromSource(m_moduleName.c_str(), m_shaderPath.c_str(), nullptr, diag.writeRef())
    };

    if (diag) logE("Slang: {}", (const char*)diag->getBufferPointer());
    if (!slangModule) { logE("Slang failed to load {}", m_shaderPath); exit(-1); }

    Slang::ComPtr<ISlangBlob> spirv;
    Slang::ComPtr<slang::IBlob> codeDiag;

    slangModule->getTargetCode(0, spirv.writeRef(), codeDiag.writeRef());

    if (codeDiag) logE("Slang: {}", (const char*)codeDiag->getBufferPointer());
    if (!spirv) { logE("Slang produced no SPIR-V for {}", m_shaderPath); exit(-1); }

    VkShaderModuleCreateInfo shaderModuleCI{
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = spirv->getBufferSize(),
        .pCode = (uint32_t*)spirv->getBufferPointer()
    };

    // TODO: need to add stage depending on shaders stage included
    VkPushConstantRange pushConstantRange{
        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        .size = 80//sizeof(VkDeviceAddress) + sizeof(glm::mat4)
    };
    VkPipelineLayoutCreateInfo pipelineLayoutCI{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = 0,
        .pSetLayouts = nullptr,
        .pushConstantRangeCount = 1,
        .pPushConstantRanges = &pushConstantRange
    };

    if (m_descriptorSetLayout != VK_NULL_HANDLE) {
        pipelineLayoutCI.setLayoutCount = 1,
        pipelineLayoutCI.pSetLayouts = &m_descriptorSetLayout;
    }

    VkPipelineLayout pipelineLayout{ VK_NULL_HANDLE };
    chk(vkCreatePipelineLayout(ctx.getDevice(), &pipelineLayoutCI, nullptr, &pipelineLayout));

    VkVertexInputBindingDescription vertexBinding{
        .binding = m_vertexInputBinding.binding,
        .stride = m_vertexInputBinding.stride,
        .inputRate = VK_VERTEX_INPUT_RATE_VERTEX
    };

    VkPipelineVertexInputStateCreateInfo vertexInputState{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
        .vertexBindingDescriptionCount = 1,
        .pVertexBindingDescriptions = &vertexBinding,
        .vertexAttributeDescriptionCount = static_cast<uint32_t>(m_vertexAttributes.size()),
        .pVertexAttributeDescriptions = m_vertexAttributes.data(),
    };
    VkPipelineInputAssemblyStateCreateInfo inputAssemblyState{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = m_topology
    };

    std::vector<VkPipelineShaderStageCreateInfo> shaderStages{
    {   .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
        .pNext = &shaderModuleCI,
        .stage = VK_SHADER_STAGE_VERTEX_BIT,
        .module = VK_NULL_HANDLE,
        .pName = "main"
    },
    {   .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
        .pNext = &shaderModuleCI,
        .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
        .module = VK_NULL_HANDLE,
        .pName = "main" }
    };

    // TODO: make this optional with add_dynamic()
    VkPipelineViewportStateCreateInfo viewportState{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .viewportCount = 1,
        .scissorCount = 1
    };

    VkPipelineDynamicStateCreateInfo dynamicState{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
        .dynamicStateCount = static_cast<uint32_t>(m_dynamicStates.size()),
        .pDynamicStates = m_dynamicStates.data()
    };

    VkPipelineDepthStencilStateCreateInfo depthStencilState{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
        .depthTestEnable = m_depthTestEnabled,
        .depthWriteEnable = m_depthWriteEnabled,
        .depthCompareOp = m_compareOp
    };

    uint32_t colorAttachmentCount = m_colorAttachmentFormats.size();

    VkPipelineRenderingCreateInfo renderingCI{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
        .colorAttachmentCount = colorAttachmentCount,
        .pColorAttachmentFormats = m_colorAttachmentFormats.data(),
        .depthAttachmentFormat = m_depthAttachmentFormat
    };

    std::vector<VkPipelineColorBlendAttachmentState> blendAttachments(
        colorAttachmentCount,
        { .colorWriteMask = m_colorWriteMask }
    );

    VkPipelineColorBlendStateCreateInfo colorBlendState{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = static_cast<uint32_t>(blendAttachments.size()),
        .pAttachments = blendAttachments.data()
    };
    VkPipelineRasterizationStateCreateInfo rasterizationState{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        .polygonMode = m_polygonMode,
        .cullMode = m_cullMode,
        .frontFace = m_frontFace,
        .lineWidth = 1.0f,
    };
    VkPipelineMultisampleStateCreateInfo multisampleState{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT
    };

    VkGraphicsPipelineCreateInfo pipelineCI{
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .pNext = &renderingCI,
        .stageCount = 2,
        .pStages = shaderStages.data(),
        .pVertexInputState = &vertexInputState,
        .pInputAssemblyState = &inputAssemblyState,
        .pViewportState = &viewportState,
        .pRasterizationState = &rasterizationState,
        .pMultisampleState = &multisampleState,
        .pDepthStencilState = &depthStencilState,
        .pColorBlendState = &colorBlendState,
        .pDynamicState = &dynamicState,
        .layout = pipelineLayout
    };

    VkPipeline pipeline{ VK_NULL_HANDLE };
    chk(vkCreateGraphicsPipelines(ctx.getDevice(), VK_NULL_HANDLE, 1, &pipelineCI, nullptr, &pipeline));

    return {pipeline, pipelineLayout};
}
