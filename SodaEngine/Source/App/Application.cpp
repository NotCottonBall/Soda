#include <SodaEnginePCH.h>

#include <memory>

#include "Logging/SDEAssert.h"
#include "SDL3/SDL_events.h"
#include <SDL3/SDL_init.h>

#include "App/VulkanApp.h"
#include "Logging/EngineLogger.h"

#include <SodaEngine/Application.h>
#include <SodaEngine/Logger.h>

namespace SodaEngine
{
Application::Application()
{
  m_Window = nullptr;
  m_VulkanApp = nullptr;
};
Application::~Application() = default;

bool Application::Initialize(std::string appName)
{
  m_Running = true;

  // Init Loggers
  SDELogger::Initialize();
  SDLogger::Initialize(appName);

  SDE_LOG_INFO("Initializing Application...");

  // Init Window
  if(m_Window = std::make_unique<Window>(1240, 720, appName); !m_Window)
  {
    SDE_ASSERT_CRITICAL(false, "Failed To Create Window For Soda!");
    return false;
  }

  // Initialize Vulkan
  if(m_VulkanApp = std::make_unique<VulkanApp>(m_Window); !m_VulkanApp)
  {
    SDE_ASSERT_CRITICAL(false, "Failed To Initialize VulkanApp!");
    return false;
  }

  return true;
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
