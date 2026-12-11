#include <SodaEnginePCH.hpp>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VulkanQueue.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "VulkanLogicalDevice.hpp"

namespace SodaEngine
{
VulkanLogicalDevice::VulkanLogicalDevice(
    const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
    const std::unique_ptr<VulkanQueue>& vkQueue)
{
  SDE_ASSERT_CRITICAL(CreateDevice(phyDevice, vkQueue),
                      "Failed To Create VkDevice");
  SDE_LOG_INFO("Successfully Created VulkanLogicalDevice!");
}

VulkanLogicalDevice::~VulkanLogicalDevice()
{
  if(m_Device)
    SDE_ASSERT(false, "Cannot Destroy VulkanLogicalDevice. Resources Weren't "
                      "Cleared Correctly!");
}

void VulkanLogicalDevice::Destroy()
{
  if(!m_Device)
    return;
  vkDestroyDevice(m_Device, nullptr);
  m_Device = nullptr;
}

bool VulkanLogicalDevice::CreateDevice(
    const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
    const std::unique_ptr<VulkanQueue>& vkQueue)
{
  VkPhysicalDeviceVulkan14Features supportedFeatures14{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES,
      .pNext = nullptr,
  };
  VkPhysicalDeviceVulkan13Features supportedFeatures13{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
      .pNext = &supportedFeatures14,
  };
  VkPhysicalDeviceVulkan12Features supportedFeatures12{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
      .pNext = &supportedFeatures13,
  };
  VkPhysicalDeviceFeatures2 supportedFeatures{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
      .pNext = &supportedFeatures12,
  };
  vkGetPhysicalDeviceFeatures2(phyDevice->Get(), &supportedFeatures);

  // Check for support
  if(!supportedFeatures13.dynamicRendering ||
     !supportedFeatures13.synchronization2 ||
     !supportedFeatures12.timelineSemaphore)
  {
    SDE_LOG_CRITICAL("Physical Device Doesn't Supported Required Features!");
    return false;
  }

  VkPhysicalDeviceVulkan14Features features14{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES,
      .pNext = nullptr,
  };
  VkPhysicalDeviceVulkan13Features features13{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
      .pNext = &features14,
      .dynamicRendering = VK_TRUE,
      .synchronization2 = VK_TRUE,
  };
  VkPhysicalDeviceVulkan12Features features12{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
      .pNext = &features13,
      .timelineSemaphore = VK_TRUE,
  };
  VkPhysicalDeviceFeatures2 features{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
      .pNext = &features12,
  };

  std::vector<float> queuePriorities{1.0f};
  VkDeviceQueueCreateInfo deviceQueueCreateInfo = vkQueue->CreateQueue(
      vkQueue->GetQueues().at(QueueFamilyType::Graphics).FamilyIndex,
      queuePriorities);

  const std::vector<const char*> deviceExtensions{
      VK_KHR_SWAPCHAIN_EXTENSION_NAME,
  };

  VkDeviceCreateInfo deviceCreateInfo{
      .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
      .pNext = &features,
      .queueCreateInfoCount =
          static_cast<uint32_t>(vkQueue->GetQueues().size()),
      .pQueueCreateInfos = &deviceQueueCreateInfo,
      .enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size()),
      .ppEnabledExtensionNames = deviceExtensions.data(),
      .pEnabledFeatures = nullptr,
  };

  if(vkCreateDevice(phyDevice->Get(), &deviceCreateInfo, nullptr, &m_Device) !=
     VK_SUCCESS)
  {
    SDE_LOG_CRITICAL("Failed To Create VkDevice!");
    return false;
  }

  VkQueue graphicsQueue = nullptr;
  vkGetDeviceQueue(
      m_Device, vkQueue->GetQueues().at(QueueFamilyType::Graphics).FamilyIndex,
      0, &graphicsQueue);

  if(!graphicsQueue)
  {
    SDE_LOG_CRITICAL("Failed To Get A Graphics Queue!");
    return false;
  }
  vkQueue->GetQueueOfType(QueueFamilyType::Graphics).Queue = graphicsQueue;

  return true;
}
} // namespace SodaEngine
