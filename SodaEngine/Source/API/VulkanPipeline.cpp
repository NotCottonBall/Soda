#include <SodaEnginePCH.hpp>

#include <memory>
#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VulkanLogicalDevice.hpp"
#include "App/VulkanApp.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "SodaEngine/Application.hpp"
#include "SodaEngine/Shader.hpp"
#include "VulkanPipeline.hpp"

namespace SodaEngine
{
// Helpers
VkShaderStageFlagBits SodaShaderTypeToVkShaderStage(ShaderType type)
{
  switch(type)
  {
  case ShaderType::Unknown:
    SDE_LOG_ERROR("Unrecognized Shader Type {}", ShaderTypeToString(type));
  case ShaderType::Vertex:
    return VK_SHADER_STAGE_VERTEX_BIT;
  case ShaderType::Fragment:
    return VK_SHADER_STAGE_FRAGMENT_BIT;
  default:
    SDE_LOG_ERROR("Unrecognized Shader Type {}", ShaderTypeToString(type));
    break;
  }
}

// Pipeline Layout //
PipelineLayout::PipelineLayout(const VulkanLogicalDevice& device,
                               uint32_t layoutCount,
                               uint32_t pushConstantRangeCount)
    : LayoutCount(layoutCount), PushConstantRnageCount(pushConstantRangeCount)
{
  VkPipelineLayoutCreateInfo layoutCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
      .setLayoutCount = LayoutCount,
      .pushConstantRangeCount = PushConstantRnageCount,
  };

  if(vkCreatePipelineLayout(device.Get(), &layoutCreateInfo, nullptr,
                            &m_VulkanPipelineLayout))
  {
    SDE_ASSERT_CRITICAL(false, "Failed To Create PipelineLayout!");
  }
}

PipelineLayout::~PipelineLayout()
{
  SDE_ASSERT(
      !m_VulkanPipelineLayout,
      "Cannot Destroy PipelineLayout. Reosurces Weren't Deleted Correctly!");
}

void PipelineLayout::Destroy(const VulkanLogicalDevice& logicalDevice)
{
  vkDestroyPipelineLayout(logicalDevice.Get(), m_VulkanPipelineLayout, nullptr);
  m_VulkanPipelineLayout = nullptr;
}

// Vulkan Pipeline //
VulkanPipeline::VulkanPipeline(
    const VulkanLogicalDevice& logicalDevice,
    const std::vector<std::shared_ptr<Shader>>& shaders,
    const std::shared_ptr<PipelineLayout>& pipelineLayout)
    : m_Shaders(shaders), m_PipelineLayout(pipelineLayout)
{
  SDE_ASSERT_CRITICAL(Initialize(logicalDevice),
                      "Failed To Create VulkanPipeline!");
  SDE_LOG_INFO("Successfully Created Vulkan Pipeline!");
}

VulkanPipeline::~VulkanPipeline()
{
  SDE_ASSERT(
      !m_Pipeline,
      "Cannot Destroy VulkanPipeline. Resources Weren't Desroyed Correctly!");
}

void VulkanPipeline::Destroy(const VulkanLogicalDevice& logicalDevice)
{
  vkDestroyPipeline(logicalDevice.Get(), m_Pipeline, nullptr);
  m_Pipeline = nullptr;
}

bool VulkanPipeline::Initialize(const VulkanLogicalDevice& logicalDevice)
{
  std::vector<VkPipelineShaderStageCreateInfo> shaderStageCreateInfos{};
  for(const auto& shader : m_Shaders)
  {
    shaderStageCreateInfos.push_back(VkPipelineShaderStageCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
        .stage = SodaShaderTypeToVkShaderStage(shader->GetType()),
        .module = shader->Get(),
        .pName = shader->GetEntryPoint().c_str(),
    });
  }

  VkPipelineVertexInputStateCreateInfo vertexInputStateCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
  };

  VkPipelineInputAssemblyStateCreateInfo inputAssemblyStateCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
      .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
  };

  VkPipelineDepthStencilStateCreateInfo depthStencilCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
      .depthTestEnable = VK_TRUE,
      .depthWriteEnable = VK_TRUE,
      .depthCompareOp = VK_COMPARE_OP_LESS,
      .stencilTestEnable = VK_FALSE,
  };

  VkPipelineViewportStateCreateInfo viewportStateCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
      .viewportCount = 1,
      .pViewports = nullptr,
      .scissorCount = 1,
      .pScissors = nullptr,
  };

  VkPipelineRasterizationStateCreateInfo rasterizationStateCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
      .polygonMode = VK_POLYGON_MODE_FILL,
      .cullMode = VK_CULL_MODE_BACK_BIT,
      .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
      .lineWidth = 1.0f,
  };

  VkPipelineMultisampleStateCreateInfo multisampleStateCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
      .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
  };

  VkPipelineColorBlendAttachmentState colorBlendAttachmentState{
      .blendEnable = VK_FALSE,
      .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                        VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
  };
  VkPipelineColorBlendStateCreateInfo colorBlendStateCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
      .attachmentCount = 1,
      .pAttachments = &colorBlendAttachmentState,
  };

  std::vector<VkDynamicState> dynamicStates{
      VK_DYNAMIC_STATE_VIEWPORT,
      VK_DYNAMIC_STATE_SCISSOR,
  };
  VkPipelineDynamicStateCreateInfo dynamicStateCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
      .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
      .pDynamicStates = dynamicStates.data(),
  };

  const VkFormat colorAttachmentFormat =
      static_cast<VkFormat>(VulkanApp::GetSpwanchainImageFormat());
  VkPipelineRenderingCreateInfo renderingCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
      .colorAttachmentCount = 1,
      .pColorAttachmentFormats = &colorAttachmentFormat,
      .depthAttachmentFormat =
          static_cast<VkFormat>(VulkanApp::GetDepthBufferImageFormat()),
  };

  // FINALLY TT
  VkGraphicsPipelineCreateInfo graphicsPipelineCreateInfo{
      .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
      .pNext = &renderingCreateInfo,
      .stageCount = static_cast<uint32_t>(shaderStageCreateInfos.size()),
      .pStages = shaderStageCreateInfos.data(),
      .pVertexInputState = &vertexInputStateCreateInfo,
      .pInputAssemblyState = &inputAssemblyStateCreateInfo,
      .pViewportState = &viewportStateCreateInfo,
      .pRasterizationState = &rasterizationStateCreateInfo,
      .pMultisampleState = &multisampleStateCreateInfo,
      .pDepthStencilState = &depthStencilCreateInfo,
      .pColorBlendState = &colorBlendStateCreateInfo,
      .pDynamicState = &dynamicStateCreateInfo,
      .layout = m_PipelineLayout->Get(),
      .renderPass = VK_NULL_HANDLE,
  };

  if(vkCreateGraphicsPipelines(logicalDevice.Get(), nullptr, 1,
                               &graphicsPipelineCreateInfo, nullptr,
                               &m_Pipeline) != VK_SUCCESS)
  {
    SDE_LOG_ERROR("Failed To Create VkPipeline!");
    return false;
  }

  return true;
}
} // namespace SodaEngine
