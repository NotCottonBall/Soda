#include <SodaEnginePCH.hpp>

#include <memory>
#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VulkanLogicalDevice.hpp"
#include "API/VulkanPhysicalDevice.hpp"
#include "API/VulkanQueue.hpp"
#include "API/VulkanSwapchain.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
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
  SDE_LOG_INFO("Destroying VulkanApp Resources...");

  if(m_Swapchain)
  {
    m_Swapchain->DestroySwapchain(m_PhysicalDevice, m_LogicalDevice, m_Surface,
                                  m_VMA);
    m_Swapchain.reset();
  }

  if(m_VMA)
  {
    m_VMA->Destroy();
    m_VMA.reset();
  }

  if(m_LogicalDevice)
  {
    m_LogicalDevice->Destroy();
    m_LogicalDevice.reset();
  }

  if(m_Surface)
  {
    m_Surface->Destroy();
    m_Surface.reset();
  }

  if(m_Instance)
  {
    m_Instance->Destroy();
    m_Instance.reset();
  }

  m_PhysicalDevice.reset();
}

bool VulkanApp::Initialize(const std::unique_ptr<Window>& window)
{
  if(m_Instance = std::make_unique<VulkanInstance>(); !m_Instance)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanInstance For Application!");
    return false;
  }

  if(m_Surface =
         std::make_unique<VulkanSurface>(window->Get(), m_Instance->Get());
     !m_Surface)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanSurface For Application!");
    return false;
  }

  if(m_PhysicalDevice =
         std::make_unique<VulkanPhysicalDevice>(m_Instance, m_Surface);
     !m_PhysicalDevice)
  {
    SDE_LOG_CRITICAL("Failed To Initialize VulkanPhysicalDevice!");
    return false;
  }

  if(m_Queue = std::make_unique<VulkanQueue>(m_PhysicalDevice, m_Surface);
     !m_Queue)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanQueue!");
    return false;
  }

  if(m_LogicalDevice =
         std::make_unique<VulkanLogicalDevice>(m_PhysicalDevice, m_Queue);
     !m_LogicalDevice)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanLogicalDevice!");
    return false;
  }

  if(m_VMA =
         std::make_unique<VMA>(m_Instance, m_PhysicalDevice, m_LogicalDevice);
     !m_VMA)
  {
    SDE_LOG_CRITICAL("Failed To Create VMA!");
    return false;
  }

  if(m_Swapchain = std::make_unique<VulkanSwapchain>(
         static_cast<uint32_t>(window->GetWidth()),
         static_cast<uint32_t>(window->GetHeight()), m_PhysicalDevice,
         m_LogicalDevice, m_Surface, m_VMA);
     !m_Swapchain)
  {
    SDE_LOG_CRITICAL("Failed To Create VulkanSwapchain!");
    return false;
  }

  // Creating Shaders
  // Remove These Comments Only After You Write Shader Code...
  //   m_Shaders.push_back(std::make_unique<Shader>(
  //       ShaderType::Vertex, "Assets/Shaders/Default.vert.glsl"));
  //   SDE_ASSERT_CRITICAL(GetShaderOfType(ShaderType::Vertex),
  //                       "Failed To Create Shader At Path: {}",
  //                       "Assets/Shaders/Default.vert.glsl");
  //
  //   m_Shaders.push_back(std::make_unique<Shader>(
  //       ShaderType::Fragment, "Assets/Shaders/Default.frag.glsl"));
  //   SDE_ASSERT_CRITICAL(GetShaderOfType(ShaderType::Fragment),
  //                       "Failed To Create Shader At Path: {}",
  //                       "Assets/Shaders/Default.frag.glsl");

  return true;
}

// Getters
const Shader* VulkanApp::GetShaderOfType(ShaderType type)
{
  if(m_Shaders.empty())
  {
    SDE_LOG_ERROR("No Shaders Are Found Created Inside This Application.");
    return nullptr;
  }

  for(const auto& s : m_Shaders)
  {
    if(s->GetType() == type)
      return s.get();
  }

  return nullptr;
}
} // namespace SodaEngine
