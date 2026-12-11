#pragma once

#include <memory>

#include "API/VulkanPhysicalDevice.hpp"
#include "API/VulkanQueue.hpp"

struct VkDevice_T;
typedef VkDevice_T* VkDevice;

namespace SodaEngine
{
class VulkanLogicalDevice
{
private:
  bool CreateDevice(const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
                    const std::unique_ptr<VulkanQueue>& vkQueue);

  VkDevice m_Device;

public:
  VulkanLogicalDevice(const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
                      const std::unique_ptr<VulkanQueue>& vkQueue);
  ~VulkanLogicalDevice();

  void Destroy();

  VkDevice Get() const { return m_Device; }
};
} // namespace SodaEngine
