#pragma once

#include <memory>

#include "API/VulkanInstance.hpp"
#include "API/VulkanLogicalDevice.hpp"
#include "API/VulkanPhysicalDevice.hpp"

struct VmaAllocator_T;
typedef VmaAllocator_T* VmaAllocator;

namespace SodaEngine
{
class VMA
{
private:
  VmaAllocator m_VmaAllocator = nullptr;

private:
  bool Initialize(const std::unique_ptr<VulkanInstance>& vkInstance,
                  const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
                  const std::unique_ptr<VulkanLogicalDevice>& logicalDevice);

public:
  VMA(const std::unique_ptr<VulkanInstance>& vkInstance,
      const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
      const std::unique_ptr<VulkanLogicalDevice>& logicalDevice);
  ~VMA();

  void Destroy();

  VmaAllocator Get() const { return m_VmaAllocator; }
};
} // namespace SodaEngine
