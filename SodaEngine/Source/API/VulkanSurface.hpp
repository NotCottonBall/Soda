#pragma once

#include "API/VulkanInstance.hpp"

struct VkSurfaceKHR_T;
typedef VkSurfaceKHR_T* VkSurfaceKHR;
struct VkInstance_T;
typedef VkInstance_T* VkInstance;
struct SDL_Window;

namespace SodaEngine
{
class VulkanSurface
{
  // Variables
private:
  SDL_Window* m_Window;
  VkInstance m_VkInstance;
  VkSurfaceKHR m_Surface;

  // Functions
private:
  bool Initialize();

public:
  VulkanSurface(SDL_Window* window, VkInstance vkInstance);
  ~VulkanSurface();

  void Destroy();

  VkSurfaceKHR Get() const { return m_Surface; }
};
} // namespace SodaEngine
