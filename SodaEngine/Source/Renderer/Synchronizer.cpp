#include <SodaEnginePCH.hpp>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "Synchronizer.hpp"

namespace SodaEngine
{
Synchronizer::Synchronizer(const VulkanLogicalDevice& logicalDevice)
{
  SDE_ASSERT_CRITICAL(Initialize(logicalDevice),
                      "Failed To Create Synchronizer!");
  SDE_LOG_INFO("Successfully Created Synchronizer!");
}

Synchronizer::~Synchronizer()
{
  bool resourcesDestroyed = true;
  if(m_TimelineSemaphore)
    resourcesDestroyed = false;
  for(const auto& res : m_FrameSources)
  {
    if(res.CommandPool || res.ImageAcquiredSemaphore)
      resourcesDestroyed = false;
  }

  SDE_ASSERT(
      resourcesDestroyed,
      "Cannot Destroy Synchronizer. Resources Weren't Destroyed Correctly!");
}

void Synchronizer::Destroy(const VulkanLogicalDevice& logicalDevice)
{
  vkDestroySemaphore(logicalDevice.Get(), m_TimelineSemaphore, nullptr);
  m_TimelineSemaphore = nullptr;

  for(auto& res : m_FrameSources)
  {
    vkDestroySemaphore(logicalDevice.Get(), res.ImageAcquiredSemaphore,
                       nullptr);
    res.ImageAcquiredSemaphore = nullptr;
    vkDestroyCommandPool(logicalDevice.Get(), res.CommandPool, nullptr);
    res.CommandPool = nullptr;
  }
}

bool Synchronizer::Initialize(const VulkanLogicalDevice& logicalDevice)
{
  // Creating Semaphore(s)
  // Timeline Semaphore
  VkSemaphoreTypeCreateInfo semaphoreTypeInfo{
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO,
      .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE,
      .initialValue = SynchronizerSettings::MaxFramesInFlight,
  };
  VkSemaphoreCreateInfo semaphoreCreateInfo{
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
      .pNext = &semaphoreTypeInfo,
  };
  if(vkCreateSemaphore(logicalDevice.Get(), &semaphoreCreateInfo, nullptr,
                       &m_TimelineSemaphore) != VK_SUCCESS)
  {
    SDE_LOG_ERROR("Failed To Create Timeline Semaphore!");
    return false;
  }

  for(auto& res : m_FrameSources)
  {
    VkSemaphoreCreateInfo resSemaphoreCreateInfo{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    };
    if(vkCreateSemaphore(logicalDevice.Get(), &resSemaphoreCreateInfo, nullptr,
                         &res.ImageAcquiredSemaphore) != VK_SUCCESS)
    {
      SDE_LOG_ERROR("Failed To Create Semaphore For FrameResouce");
      return false;
    }
  }

  return true;
}
} // namespace SodaEngine