#pragma once

#include <memory>

#include "API/VMA.hpp"
#include "API/VulkanInstance.hpp"
#include "API/VulkanLogicalDevice.hpp"
#include "API/VulkanPhysicalDevice.hpp"
#include "API/VulkanPipeline.hpp"
#include "API/VulkanQueue.hpp"
#include "API/VulkanSurface.hpp"
#include "API/VulkanSwapchain.hpp"
#include "Renderer/CommandBuffer.hpp"
#include "Renderer/Synchronizer.hpp"

#include <SodaEngine/Shader.hpp>
#include <SodaEngine/Window.hpp>

namespace SodaEngine
{
#define TOTAL_NUMBER_OF_VULKAN_PIPELINE_SHADERS 6

class VulkanApp
{
private:
  std::unique_ptr<VulkanInstance> m_Instance = nullptr;
  std::unique_ptr<VulkanSurface> m_Surface = nullptr;
  std::unique_ptr<VulkanPhysicalDevice> m_PhysicalDevice = nullptr;
  std::unique_ptr<VulkanQueue> m_Queue = nullptr;
  std::unique_ptr<VulkanLogicalDevice> m_LogicalDevice = nullptr;
  std::unique_ptr<VulkanSwapchain> m_Swapchain = nullptr;

  std::unique_ptr<VMA> m_VMA = nullptr;

  std::vector<std::shared_ptr<Shader>> m_Shaders;
  static int m_SwapchainImageFormat;
  static int m_DepthBufferImageFormat;

  std::shared_ptr<PipelineLayout> m_PipelineLayout = nullptr;
  std::unique_ptr<VulkanPipeline> m_Pipeline = nullptr;
  std::unique_ptr<Synchronizer> m_Synchronizer = nullptr;
  std::unique_ptr<CommandBuffer> m_CommandBuffer = nullptr;

private:
  bool Initialize(const std::unique_ptr<Window>& window);

public:
  VulkanApp(const std::unique_ptr<Window>& window);
  ~VulkanApp() = default;

  void Destroy();

  // Getters
  // Static
  static const int GetSpwanchainImageFormat() { return m_SwapchainImageFormat; }
  static const int GetDepthBufferImageFormat()
  {
    return m_DepthBufferImageFormat;
  }

  // Non Static
  VulkanLogicalDevice* GetLogicalDevice() const
  {
    return m_LogicalDevice.get();
  }
  const Shader* GetShaderOfType(ShaderType type) const;
};
} // namespace SodaEngine
