#pragma once

#include <array>

#include "API/VulkanLogicalDevice.hpp"

struct VkCommandPool_T;
typedef VkCommandPool_T* VkCommandPool;
struct VkCommandBuffer_T;
typedef VkCommandBuffer_T* VkCommandBuffer;
struct VkSemaphore_T;
typedef VkSemaphore_T* VkSemaphore;

namespace SodaEngine
{
struct SynchronizerSettings
{
  static constexpr int MaxFramesInFlight = 2;
};

struct FrameResources
{
  VkCommandPool CommandPool = nullptr;
  VkCommandBuffer CommandBuffer = nullptr;
  VkSemaphore ImageAcquiredSemaphore = nullptr;
};

class Synchronizer
{
private:
  VkSemaphore m_TimelineSemaphore = nullptr;
  std::array<FrameResources, SynchronizerSettings::MaxFramesInFlight>
      m_FrameSources;

private:
  bool Initialize(const VulkanLogicalDevice& logicalDevice);

public:
  Synchronizer(const VulkanLogicalDevice& logicalDevice);
  ~Synchronizer();

  void Destroy(const VulkanLogicalDevice& logicalDevice);

  // Getters
  std::array<FrameResources, SynchronizerSettings::MaxFramesInFlight>&
  GetFrameResources()
  {
    return m_FrameSources;
  }
  const std::array<FrameResources, SynchronizerSettings::MaxFramesInFlight>&
  GetFrameResources() const
  {
    return m_FrameSources;
  }

  const VkSemaphore& GetTimelineSemaphoer() { return m_TimelineSemaphore; }
};
} // namespace SodaEngine