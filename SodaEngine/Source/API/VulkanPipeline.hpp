#pragma once

#include <memory>

#include "API/VulkanLogicalDevice.hpp"
#include "SodaEngine/Shader.hpp"

struct VkPipelineLayout_T;
typedef VkPipelineLayout_T* VkPipelineLayout;
struct VkPipeline_T;
typedef VkPipeline_T* VkPipeline;

namespace SodaEngine
{
class PipelineLayout
{
private:
  VkPipelineLayout m_VulkanPipelineLayout;

public:
  uint32_t LayoutCount = 0;
  uint32_t PushConstantRnageCount = 0;

public:
  PipelineLayout(const VulkanLogicalDevice& device, uint32_t layoutCount = 0,
                 uint32_t pushConstantRange = 0);
  ~PipelineLayout();

  void Destroy(const VulkanLogicalDevice& logicalDevice);

  // Getters
  VkPipelineLayout Get() { return m_VulkanPipelineLayout; }
};

class VulkanPipeline
{
private:
  std::vector<std::shared_ptr<Shader>> m_Shaders{};
  std::shared_ptr<PipelineLayout> m_PipelineLayout;
  VkPipeline m_Pipeline;

private:
  bool Initialize(const VulkanLogicalDevice& logicalDevice);

public:
  VulkanPipeline(const VulkanLogicalDevice& logicalDevice,
                 const std::vector<std::shared_ptr<Shader>>& shaders,
                 const std::shared_ptr<PipelineLayout>& pipelineLayout);
  ~VulkanPipeline();

  void Destroy(const VulkanLogicalDevice& logicalDevice);

  // Getters
  VkPipeline Get() const { return m_Pipeline; }
};
} // namespace SodaEngine
