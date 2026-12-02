#pragma once

#include "API/VKLogicalDevice.h"

struct VkPipelineLayout_T;
typedef VkPipelineLayout_T *VkPipelineLayout;

namespace Flat
{
class PipelineLayout
{
public:
  VkPipelineLayout VulkanPipelineLayout;
  uint32_t LayoutCount = 0;
  uint32_t PushConstantRnageCount = 0;

public:
  PipelineLayout(const std::unique_ptr<VKLogicalDevice> &device,
                 uint32_t layoutCount = 0, uint32_t pushConstantRange = 0);
};

class VKPipeline
{
public:
  VKPipeline();
  ~VKPipeline();
};
} // namespace Flat
