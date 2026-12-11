#pragma once

#include <cstdint>
#include <memory>
#include <unordered_map>

#include "API/VulkanPhysicalDevice.hpp"
#include "API/VulkanSurface.hpp"
#include "Logging/SDEAssert.hpp"

struct VkDeviceQueueCreateInfo;
struct VkQueue_T;
typedef VkQueue_T* VkQueue;

namespace SodaEngine
{
enum class QueueFamilyType
{
  Unknowmn = 0,
  Graphics,
};
struct QueueInfo
{
  uint32_t FamilyIndex = UINT32_MAX;
  VkQueue Queue = nullptr;
};

static const std::string QueueFamilyTypeToString(QueueFamilyType type)
{
  switch(type)
  {
  case QueueFamilyType::Unknowmn:
    return "Unknown";
  case QueueFamilyType::Graphics:
    return "Graphics";
  }
}

class VulkanQueue
{
private:
  std::unordered_map<QueueFamilyType, QueueInfo> m_Queues{};

private:
  bool FindQueueFamily(const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
                       const std::unique_ptr<VulkanSurface>& vkSurface);

public:
  VulkanQueue(const std::unique_ptr<VulkanPhysicalDevice>& phyDevice,
              const std::unique_ptr<VulkanSurface>& vkSurface);
  ~VulkanQueue();

  VkDeviceQueueCreateInfo CreateQueue(
      uint32_t queueFamIndex, const std::vector<float>& queuePriorities);

  // Getters
  const std::unordered_map<QueueFamilyType, QueueInfo>& GetQueues()
  {
    return m_Queues;
  }
  QueueInfo& GetQueueOfType(QueueFamilyType type)
  {
    SDE_ASSERT_CRITICAL(m_Queues.contains(type),
                        "Trying To Get Queue Of Type {}. Which Is Not Created!",
                        QueueFamilyTypeToString(type));
    return m_Queues.at(type);
  }
  const QueueInfo& GetQueueOfType(QueueFamilyType type) const
  {
    SDE_ASSERT_CRITICAL(m_Queues.contains(type),
                        "Trying To Get Queue Of Type {}. Which Is Not Created!",
                        QueueFamilyTypeToString(type));
    return m_Queues.at(type);
  }
};
} // namespace SodaEngine
