#include <SodaEnginePCH.hpp>

#include "SDL3/SDL_error.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include <SDL3/SDL_surface.h>
#include <vulkan/vulkan_core.h>

#include "API/VulkanInstance.hpp"
#include "API/VulkanSurface.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"

namespace SodaEngine
{
VulkanSurface::VulkanSurface(SDL_Window* window, VkInstance vkInstance)
    : m_Window(window), m_VkInstance(vkInstance)
{
  SDE_ASSERT_CRITICAL(Initialize(), "Failed To Create Surface!");
  SDE_LOG_INFO("Successfully Created A VulkanSurface!");
}

VulkanSurface::~VulkanSurface()
{
  if(m_Surface)
    SDE_ASSERT(
        false,
        "Cannot Destroy VulkanSurface. Resources Weren't Destroyed Correctly!");
}

void VulkanSurface::Destroy()
{
  if(!m_Surface)
    return;

  SDL_Vulkan_DestroySurface(m_VkInstance, m_Surface, nullptr);
  m_Surface = nullptr;
}

bool VulkanSurface::Initialize()
{
  if(!SDL_Vulkan_CreateSurface(m_Window, m_VkInstance, nullptr, &m_Surface))
  {
    SDE_LOG_CRITICAL("Failed To Create SDL Vulkan Surface. \nCause: {}",
                     SDL_GetError());
    return false;
  }

  return true;
}
} // namespace SodaEngine
