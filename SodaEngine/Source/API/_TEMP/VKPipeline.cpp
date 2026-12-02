#include <FlatPCH.h>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VKLogicalDevice.h"
#include "Core/FAssert.h"
#include "Core/FLog.h"
#include "VKPipeline.h"

namespace Flat
{
PipelineLayout::PipelineLayout(const std::unique_ptr<VKLogicalDevice> &device,
                               uint32_t layoutCount,
                               uint32_t pushConstantRangeCount)
    : LayoutCount(layoutCount), PushConstantRnageCount(pushConstantRangeCount)
{
  VkPipelineLayoutCreateInfo layoutCreateInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
      .setLayoutCount = LayoutCount,
      .pushConstantRangeCount = PushConstantRnageCount,
  };

  if(vkCreatePipelineLayout(device->Get(), &layoutCreateInfo, nullptr,
                            &VulkanPipelineLayout))
  {
    FAssert(false, "Failed To Create PipelineLayout...");
  }
}
} // namespace Flat
