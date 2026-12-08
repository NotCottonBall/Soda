#include <SodaEnginePCH.hpp>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#define VMA_STATIC_VULKAN_FUNCTIONS 0
#define VMA_DYNAMIC_VULKAN_FUNCTIONS 1
#define VMA_IMPLEMENTATION
#include <vk_mem_alloc.h>

#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "VMA.hpp"

namespace SodaEngine
{
VMA::VMA(const std::unique_ptr<VulkanInstance>& vkInstance,
         const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
         const std::unique_ptr<VulkanLogicalDevice>& logicalDevice)
{
  SDE_ASSERT_CRITICAL(Initialize(vkInstance, phyDevice, logicalDevice),
                      "Failed To Initalize VMA!");
  SDE_LOG_INFO("Successfully Initialized VMA!");
}

VMA::~VMA()
{
  if(m_VmaAllocator)
  {
    SDE_ASSERT(false,
               "Cannot Destroy VMA. Resources Weren't Destroyed Correctly!");
  }
}

void VMA::Destroy()
{
  if(!m_VmaAllocator)
    return;

  vmaDestroyAllocator(m_VmaAllocator);
  m_VmaAllocator = nullptr;
}

bool VMA::Initialize(const std::unique_ptr<VulkanInstance>& vkInstance,
                     const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
                     const std::unique_ptr<VulkanLogicalDevice>& logicalDevice)
{
  VmaVulkanFunctions vulkanFunctions{};
  VmaAllocatorCreateInfo vmaAllocCreateInfo{
      .flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT,
      .physicalDevice = phyDevice->Get(),
      .device = logicalDevice->Get(),
      .pVulkanFunctions = &vulkanFunctions,
      .instance = vkInstance->Get(),
      .vulkanApiVersion = VK_API_VERSION_1_4,
  };

  vmaImportVulkanFunctionsFromVolk(&vmaAllocCreateInfo, &vulkanFunctions);
  if(vmaCreateAllocator(&vmaAllocCreateInfo, &m_VmaAllocator) != VK_SUCCESS)
  {
    SDE_LOG_CRITICAL("Failed To Create VmaAllocator!");
    return false;
  }

  return true;
}
} // namespace SodaEngine
