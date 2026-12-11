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

struct VulkanAppResources
{
  std::unique_ptr<VulkanInstance> Instance = nullptr;
  std::unique_ptr<VulkanSurface> Surface = nullptr;
  std::unique_ptr<VulkanPhysicalDevice> PhysicalDevice = nullptr;
  std::unique_ptr<VulkanQueue> Queue = nullptr;
  std::unique_ptr<VulkanLogicalDevice> LogicalDevice = nullptr;
  std::unique_ptr<VulkanSwapchain> Swapchain = nullptr;

  std::unique_ptr<VMA> VMA = nullptr;

  std::vector<std::shared_ptr<Shader>> Shaders{};

  std::shared_ptr<PipelineLayout> PipelineLayout = nullptr;
  std::unique_ptr<VulkanPipeline> Pipeline = nullptr;
  std::unique_ptr<Synchronizer> Synchronizer = nullptr;
  std::unique_ptr<CommandBuffer> CommandBuffer = nullptr;
};

class VulkanApp
{
private:
  static int m_SwapchainImageFormat;
  static int m_DepthBufferImageFormat;

  VulkanAppResources m_VulkanAppResources;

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
  // Vulkan Resources
  VulkanAppResources& GetResources() { return m_VulkanAppResources; }
  const VulkanAppResources& GetResources() const
  {
    return m_VulkanAppResources;
  }
  const Shader* GetShaderOfType(ShaderType type) const;
};
} // namespace SodaEngine
