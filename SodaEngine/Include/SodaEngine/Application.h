#pragma once

#include <memory>

// @NOTE: Do Not Include Files Outside The Include Folder.
// This is because there are some objects in this class which are present in
// headers that we don't want to give any public access to.
// Instead, we forward declare.
#include <SodaEngine/Window.h>

namespace SodaEngine
{
// Forward Declarations
class VulkanInstance;
class VulkanSurface;

class Application
{
private:
  bool m_Running = false;
  std::unique_ptr<Window> m_Window;

  // Vulkan Stuff
  std::unique_ptr<VulkanInstance> m_VkInstace;
  std::unique_ptr<VulkanSurface> m_VkSurface;

public:
  Application();
  ~Application();

  bool Initialize(std::string appName);
  void Run();
  void Quit();
};
} // namespace SodaEngine
