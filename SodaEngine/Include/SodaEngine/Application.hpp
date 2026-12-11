#pragma once

#include <cstdint>
#include <memory>

// @NOTE: Do Not Include Files Outside The Include Folder.
// This is because there are some objects in this class which are present in
// headers that we don't want to give any public access to.
// Instead, we forward declare.
#include "Window.hpp"

namespace SodaEngine
{
// Forward Declarations
class VulkanApp;
class Renderer;

class Application
{
private:
  static Application* m_Application;

  bool m_Running = false;
  std::unique_ptr<Window> m_Window;
  std::unique_ptr<VulkanApp> m_VulkanApp;
  std::unique_ptr<Renderer> m_Renderer;

public:
  Application();
  ~Application();

  bool Initialize(std::string appName, uint32_t width = 800,
                  uint32_t height = 600);
  void Run();
  void Quit();

  // Getters
  // static
  inline static Application& Get() { return *m_Application; }

  // Non Static
  const std::unique_ptr<Window>& GetWindow() const { return m_Window; }
};
} // namespace SodaEngine
