#include <SodaEnginePCH.hpp>

#include <memory>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VulkanLogicalDevice.hpp"
#include "API/VulkanPhysicalDevice.hpp"
#include "API/VulkanPipeline.hpp"
#include "API/VulkanQueue.hpp"
#include "API/VulkanSwapchain.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "Renderer/Synchronizer.hpp"
#include "VulkanApp.hpp"

#include <SodaEngine/Shader.hpp>
#include <SodaEngine/Window.hpp>

namespace SodaEngine
{
int VulkanApp::m_SwapchainImageFormat = VK_FORMAT_B8G8R8A8_SRGB;
int VulkanApp::m_DepthBufferImageFormat = VK_FORMAT_D32_SFLOAT;

VulkanApp::VulkanApp(const std::unique_ptr<Window>& window)
{
  SDE_ASSERT_CRITICAL(Initialize(window), "Failed To Initialize VulkanApp!");
  SDE_LOG_INFO("Successfully Initialized Vulkan App!");
}

void VulkanApp::Destroy()
{
  vkDeviceWaitIdle(m_VulkanAppResources.LogicalDevice->Get());

  SDE_LOG_INFO("Destroying VulkanApp Resources...");

  if(m_VulkanAppResources.Synchronizer)
    m_VulkanAppResources.Synchronizer->Destroy(
        *m_VulkanAppResources.LogicalDevice);

  if(m_VulkanAppResources.PipelineLayout)
    m_VulkanAppResources.PipelineLayout->Destroy(
        *m_VulkanAppResources.LogicalDevice);
  if(m_VulkanAppResources.Pipeline)
    m_VulkanAppResources.Pipeline->Destroy(*m_VulkanAppResources.LogicalDevice);

  for(const auto& shader : m_VulkanAppResources.Shaders)
    shader->Destroy(*m_VulkanAppResources.LogicalDevice);

  m_VulkanAppResources.Swapchain->DestroySwapchain(m_VulkanAppResources);

  if(m_VulkanAppResources.VMA)
  {
    m_VulkanAppResources.VMA->Destroy();
    m_VulkanAppResources.VMA.reset();
  }

  if(m_VulkanAppResources.LogicalDevice)
  {
    m_VulkanAppResources.LogicalDevice->Destroy();
    m_VulkanAppResources.LogicalDevice.reset();
  }

  if(m_VulkanAppResources.Surface)
  {
    m_VulkanAppResources.Surface->Destroy();
    m_VulkanAppResources.Surface.reset();
  }

  if(m_VulkanAppResources.Instance)
  {
    m_VulkanAppResources.Instance->Destroy();
    m_VulkanAppResources.Instance.reset();
  }

  m_VulkanAppResources.PhysicalDevice.reset();
}

bool VulkanApp::Initialize(const std::unique_ptr<Window>& window)
{
  if(m_VulkanAppResources.Instance = std::make_unique<VulkanInstance>();
     !m_VulkanAppResources.Instance)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanInstance For Application!");
    return false;
  }

  if(m_VulkanAppResources.Surface = std::make_unique<VulkanSurface>(
         window->Get(), m_VulkanAppResources.Instance->Get());
     !m_VulkanAppResources.Surface)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanSurface For Application!");
    return false;
  }

  if(m_VulkanAppResources.PhysicalDevice =
         std::make_unique<VulkanPhysicalDevice>(m_VulkanAppResources.Instance,
                                                m_VulkanAppResources.Surface);
     !m_VulkanAppResources.PhysicalDevice)
  {
    SDE_LOG_CRITICAL("Failed To Initialize VulkanPhysicalDevice!");
    return false;
  }

  if(m_VulkanAppResources.Queue = std::make_unique<VulkanQueue>(
         m_VulkanAppResources.PhysicalDevice, m_VulkanAppResources.Surface);
     !m_VulkanAppResources.Queue)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanQueue!");
    return false;
  }

  if(m_VulkanAppResources.LogicalDevice = std::make_unique<VulkanLogicalDevice>(
         m_VulkanAppResources.PhysicalDevice, m_VulkanAppResources.Queue);
     !m_VulkanAppResources.LogicalDevice)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanLogicalDevice!");
    return false;
  }

  if(m_VulkanAppResources.VMA = std::make_unique<VMA>(
         m_VulkanAppResources.Instance, m_VulkanAppResources.PhysicalDevice,
         m_VulkanAppResources.LogicalDevice);
     !m_VulkanAppResources.VMA)
  {
    SDE_LOG_CRITICAL("Failed To Create VMA!");
    return false;
  }

  if(m_VulkanAppResources.Swapchain = std::make_unique<VulkanSwapchain>(
         static_cast<uint32_t>(window->GetWidth()),
         static_cast<uint32_t>(window->GetHeight()), m_VulkanAppResources);
     !m_VulkanAppResources.Swapchain)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanSwapchain!");
    return false;
  }

  // Creating Shaders
  m_VulkanAppResources.Shaders.push_back(std::make_shared<Shader>(
      *m_VulkanAppResources.LogicalDevice, ShaderType::Vertex,
      "Assets/Shaders/Default.vert.glsl"));
  SDE_ASSERT_CRITICAL(GetShaderOfType(ShaderType::Vertex),
                      "Failed To Create Shader At Path: {}",
                      "Assets/Shaders/Default.vert.glsl");

  m_VulkanAppResources.Shaders.push_back(std::make_shared<Shader>(
      *m_VulkanAppResources.LogicalDevice, ShaderType::Fragment,
      "Assets/Shaders/Default.frag.glsl"));
  SDE_ASSERT_CRITICAL(GetShaderOfType(ShaderType::Fragment),
                      "Failed To Create Shader At Path: {}",
                      "Assets/Shaders/Default.frag.glsl");

  // Creating Pipeline
  if(m_VulkanAppResources.PipelineLayout = std::make_shared<PipelineLayout>(
         *m_VulkanAppResources.LogicalDevice, 0, 0);
     m_VulkanAppResources.PipelineLayout == nullptr)
  {
    SDE_LOG_CRITICAL("Failed To Create Pipeline Layout For VulkanPipeline!");
    return false;
  }
  if(m_VulkanAppResources.Pipeline = std::make_unique<VulkanPipeline>(
         *m_VulkanAppResources.LogicalDevice, m_VulkanAppResources.Shaders,
         m_VulkanAppResources.PipelineLayout);
     m_VulkanAppResources.Pipeline == nullptr)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanPipeline!");
    return false;
  }

  // Synchronizers(Semaphores) And Command Buffers
  if(m_VulkanAppResources.Synchronizer =
         std::make_unique<Synchronizer>(*m_VulkanAppResources.LogicalDevice);
     m_VulkanAppResources.Synchronizer == nullptr)
  {

    SDE_LOG_CRITICAL("Failed To Create Synchronizer!");
    return false;
  }

  if(m_VulkanAppResources.CommandBuffer = std::make_unique<CommandBuffer>(
         *m_VulkanAppResources.LogicalDevice, *m_VulkanAppResources.Queue,
         m_VulkanAppResources.Synchronizer->GetFrameResources());
     m_VulkanAppResources.CommandBuffer == nullptr)
  {
    SDE_LOG_CRITICAL("Failed To Create CommandBuffer!");
    return false;
  }

  return true;
}

// Getters
const Shader* VulkanApp::GetShaderOfType(ShaderType type) const
{
  if(m_VulkanAppResources.Shaders.empty())
  {
    SDE_LOG_ERROR("No Shaders Are Found Created Inside This Application.");
    return nullptr;
  }

  for(const auto& s : m_VulkanAppResources.Shaders)
  {
    if(s->GetType() == type)
      return s.get();
  }

  return nullptr;
}
} // namespace SodaEngine
