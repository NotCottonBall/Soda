#pragma once

#include <memory>

#include "API/VMA.h"
#include "API/VulkanInstance.h"
#include "API/VulkanLogicalDevice.h"
#include "API/VulkanPhysicalDevice.h"
#include "API/VulkanQueue.h"
#include "API/VulkanSurface.h"
#include "API/VulkanSwapchain.h"

#include <SodaEngine/Shader.h>
#include <SodaEngine/Window.h>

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

  std::vector<std::unique_ptr<Shader>> m_Shaders;
  static int m_SwapchainImageFormat;
  static int m_DepthBufferImageFormat;

private:
  bool Initialize(const std::unique_ptr<Window> &window);

public:
  VulkanApp(const std::unique_ptr<Window> &window);
  ~VulkanApp() = default;

  void Destroy();

  // Getters
  // Static
  static int GetSpwanchainImageFormat() { return m_SwapchainImageFormat; }
  static int GetDepthBufferImageFormat() { return m_DepthBufferImageFormat; }

  // Non Static
  VulkanLogicalDevice *GetLogicalDevice() { return m_LogicalDevice.get(); }
  const Shader *GetShaderOfType(ShaderType type);
};
} // namespace SodaEngine
