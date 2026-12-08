#include <SodaEnginePCH.hpp>

#include <cstdint>
#include <string>

#include <volk.h>

#include <vk_format_helper.h>

#include "App/VulkanApp.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "VulkanPhysicalDevice.hpp"

namespace SodaEngine
{
VulkanPhysicalDevice::VulkanPhysicalDevice(
    const std::unique_ptr<VulkanInstance> &instance,
    const std::unique_ptr<VulkanSurface> &surface)
{
  SDE_ASSERT_CRITICAL(Initialize(instance, surface),
                      "Could Not Find Physical Device!");
  SDE_LOG_INFO("Successfully Discovered A Physical Device!");
}

VulkanPhysicalDevice::~VulkanPhysicalDevice() = default;

bool VulkanPhysicalDevice::Initialize(
    const std::unique_ptr<VulkanInstance> &instance,
    const std::unique_ptr<VulkanSurface> &surface)
{
  uint32_t phyDevicesCount = 0;
  vkEnumeratePhysicalDevices(instance->Get(), &phyDevicesCount, nullptr);
  std::vector<VkPhysicalDevice> physicalDevices(phyDevicesCount);
  vkEnumeratePhysicalDevices(instance->Get(), &phyDevicesCount,
                             physicalDevices.data());

  if(physicalDevices.empty())
  {
    SDE_LOG_CRITICAL("vkEnumeratePhysicalDevices Returned 0 Devices!");
    return false;
  }

  m_PhysicalDevice = physicalDevices[0];
  for(auto &device : physicalDevices)
  {
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(device, &properties);
    if(properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
    {
      m_PhysicalDevice = device;
      break;
    }
  }

  uint32_t surfaceFormatsCount = 0;
  vkGetPhysicalDeviceSurfaceFormatsKHR(m_PhysicalDevice, surface->Get(),
                                       &surfaceFormatsCount, nullptr);
  std::vector<VkSurfaceFormatKHR> availableSurfaceFormats(surfaceFormatsCount);
  vkGetPhysicalDeviceSurfaceFormatsKHR(m_PhysicalDevice, surface->Get(),
                                       &surfaceFormatsCount,
                                       availableSurfaceFormats.data());

  if(availableSurfaceFormats.empty())
  {
    SDE_LOG_CRITICAL(
        "vkgetPhysicalDeviceSurfaceFormatsKHR Returned 0 Formats!");
    return false;
  }

  SDE_LOG_TRACE("Available Formats: ");
  for(const auto &format : availableSurfaceFormats)
    SDE_LOG_TRACE("\t {}", std::string(string_VkFormat(format.format)));
  SDE_LOG_TRACE("Requested Format For VulkanSwapchain: {}",
                std::string(string_VkFormat(static_cast<VkFormat>(
                    VulkanApp::GetSpwanchainImageFormat()))));

  bool formatFound = false;
  for(const auto &format : availableSurfaceFormats)
  {
    if(format.format ==
       static_cast<VkFormat>(VulkanApp::GetSpwanchainImageFormat()))
    {
      formatFound = true;
      break;
    }
  }

  if(!formatFound)
  {
    SDE_LOG_CRITICAL(
        "Failed To Find Requested Format In Physical Device Formats!");
    return false;
  }

  return true;
}
} // namespace SodaEngine
