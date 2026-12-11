#include <SodaEnginePCH.hpp>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VulkanQueue.hpp"
#include "CommandBuffer.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"

namespace SodaEngine
{
CommandBuffer::CommandBuffer(
    const VulkanLogicalDevice& logicalDevice, const VulkanQueue& queue,
    std::array<FrameResources, SynchronizerSettings::MaxFramesInFlight>&
        frameResources)
    : m_FrameResources(frameResources)
{
  SDE_ASSERT_CRITICAL(Initialize(logicalDevice, queue),
                      "Failed To Create CommandBuffer(s)!");
  SDE_LOG_INFO("Successfully Created CommandBuffer(s)!");
}

bool CommandBuffer::Initialize(const VulkanLogicalDevice& logicalDevice,
                               const VulkanQueue& queue)
{
  for(auto& res : m_FrameResources)
  {
    VkCommandPoolCreateInfo commandPollCreateInfo{
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex =
            queue.GetQueueOfType(QueueFamilyType::Graphics).FamilyIndex,
    };
    if(vkCreateCommandPool(logicalDevice.Get(), &commandPollCreateInfo, nullptr,
                           &res.CommandPool) != VK_SUCCESS)
    {
      SDE_LOG_ERROR("Failed To Create VkCommandPool For Frame Resources!");
      return false;
    }

    VkCommandBufferAllocateInfo commandBufferAllocInfo{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = res.CommandPool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    if(vkAllocateCommandBuffers(logicalDevice.Get(), &commandBufferAllocInfo,
                                &res.CommandBuffer) != VK_SUCCESS)
    {
      SDE_LOG_ERROR("Failed To Allocate VkCommandBuffer For Frame Resources!");
      return false;
    }
  }

  return true;
}
} // namespace SodaEngine