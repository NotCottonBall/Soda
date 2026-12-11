#pragma once

#include <memory>

#include "API/VulkanInstance.hpp"
#include "API/VulkanSurface.hpp"

struct VkPhysicalDevice_T;
typedef VkPhysicalDevice_T* VkPhysicalDevice;

namespace SodaEngine
{
class VulkanPhysicalDevice
{
private:
  VkPhysicalDevice m_PhysicalDevice;

private:
  bool Initialize(const std::unique_ptr<VulkanInstance>& instance,
                  const std::unique_ptr<VulkanSurface>& surface);

public:
  VulkanPhysicalDevice(const std::unique_ptr<VulkanInstance>& instance,
                       const std::unique_ptr<VulkanSurface>& surface);
  ~VulkanPhysicalDevice();

  // Getters
  VkPhysicalDevice Get() const { return m_PhysicalDevice; }
};
} // namespace SodaEngine
