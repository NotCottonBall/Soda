#pragma once

#include "API/VulkanLogicalDevice.hpp"
#include "API/VulkanQueue.hpp"
#include "Renderer/Synchronizer.hpp"

namespace SodaEngine
{
class CommandBuffer
{
private:
  std::array<FrameResources, SynchronizerSettings::MaxFramesInFlight>&
      m_FrameResources;

private:
  bool Initialize(const VulkanLogicalDevice& logicalDevice,
                  const VulkanQueue& queue);

public:
  CommandBuffer(
      const VulkanLogicalDevice& logicalDevice, const VulkanQueue& queue,
      std::array<FrameResources, SynchronizerSettings::MaxFramesInFlight>&
          frameResources);
};
} // namespace SodaEngine