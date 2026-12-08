#include <SodaEnginePCH.hpp>

#include <vector>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "VulkanQueue.hpp"

namespace SodaEngine
{
VulkanQueue::VulkanQueue(const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
                         const std::unique_ptr<VulkanSurface>& vkSurface)
{
  SDE_ASSERT_CRITICAL(FindQueueFamily(phyDevice, vkSurface),
                      "Failed To Initialize Vulkan Queue Families!");
  SDE_LOG_INFO("Successfully Initialized Vulkan Queue Families!");
}

VulkanQueue::~VulkanQueue() {}

bool VulkanQueue::FindQueueFamily(
    const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
    const std::unique_ptr<VulkanSurface>& vkSurface)
{
  uint32_t queueFamilyCount = 0;
  vkGetPhysicalDeviceQueueFamilyProperties2(phyDevice->Get(), &queueFamilyCount,
                                            nullptr);
  std::vector<VkQueueFamilyProperties2> queueFamProperties(queueFamilyCount);
  for(auto& i : queueFamProperties)
  {
    i.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
  }
  vkGetPhysicalDeviceQueueFamilyProperties2(phyDevice->Get(), &queueFamilyCount,
                                            queueFamProperties.data());

  if(queueFamProperties.empty())
  {
    SDE_LOG_CRITICAL(
        "vkGetPhysicalDeviceQueueFamilyProperties2 Returned 0 Families!");
    return false;
  }

  for(uint32_t i = 0; i < queueFamProperties.size(); i++)
  {
    VkBool32 queueFamPresentSupport = VK_FALSE;
    vkGetPhysicalDeviceSurfaceSupportKHR(phyDevice->Get(), i, vkSurface->Get(),
                                         &queueFamPresentSupport);

    const auto& queueFamProp = queueFamProperties[i];
    if(queueFamProp.queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT &&
       queueFamPresentSupport)
    {
      m_Queues[QueueFamilyType::Graphics] = QueueInfo{.FamilyIndex = i};
    }
  }

  return true;
}

VkDeviceQueueCreateInfo VulkanQueue::CreateQueue(
    uint32_t queueFamIndex, const std::vector<float>& queuePriorities)
{
  VkDeviceQueueCreateInfo queueCreateInfo{
      .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
      .queueFamilyIndex = queueFamIndex,
      .queueCount = static_cast<uint32_t>(queuePriorities.size()),
      .pQueuePriorities = queuePriorities.data(),
  };

  return queueCreateInfo;
}
} // namespace SodaEngine
