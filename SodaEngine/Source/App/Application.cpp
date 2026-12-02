#include <SodaEnginePCH.h>

#include "SDL3/SDL_events.h"
#include <SDL3/SDL_init.h>

#include "API/VulkanInstance.h"
#include "API/VulkanSurface.h"
#include "Logging/EngineLogger.h"
#include <SodaEngine/Application.h>
#include <SodaEngine/Logger.h>

namespace SodaEngine
{
Application::Application() = default;
Application::~Application() = default;

bool Application::Initialize(std::string appName)
{
  m_Running = true;

  // Init Loggers
  SDELogger::Initialize();
  SDLogger::Initialize(appName);

  SDE_LOG_INFO("Initializing Application...");

  // Init Window
  m_Window = std::make_unique<Window>(1240, 720, appName);

  // Initialize Vulkan
  m_VkInstace = std::make_unique<VulkanInstance>();
  m_VkSurface =
      std::make_unique<VulkanSurface>(m_Window->Get(), m_VkInstace->Get());

  return m_Running;
}

void Application::Run()
{
  while(m_Running)
  {
    SDL_Event event{0};
    while(SDL_PollEvent(&event))
    {
      switch(event.type)
      {
      case SDL_EVENT_QUIT:
        m_Running = false;
        break;
      case SDL_EVENT_WINDOW_RESIZED:
        m_Window->Resize(event.window.data1, event.window.data2);
        break;
      }
    }
  }
}

void Application::Quit()
{
  SDE_LOG_INFO("Quiting Application");
  SDL_Quit();
}
} // namespace SodaEngine
