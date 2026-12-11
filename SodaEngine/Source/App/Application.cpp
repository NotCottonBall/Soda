#include <SodaEnginePCH.hpp>

#include <memory>

#include "SDL3/SDL_events.h"
#include <SDL3/SDL_init.h>

#include "App/VulkanApp.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "Renderer/Renderer.hpp"

#include <SodaEngine/Application.hpp>
#include <SodaEngine/Logger.hpp>

namespace SodaEngine
{
Application* Application::m_Application = nullptr;

Application::Application()
{
  SDE_ASSERT_CRITICAL(
      !m_Application,
      "An Instance Of Application Exists. You Are Trying To Create More Than 1 "
      "Application Instance!");
  m_Application = this;

  m_Window = nullptr;
  m_VulkanApp = nullptr;
  m_Renderer = nullptr;
};
Application::~Application() {};

bool Application::Initialize(std::string appName, uint32_t width,
                             uint32_t height)
{
  m_Running = true;

  // Init Loggers
  SDELogger::Initialize();
  SDLogger::Initialize(appName);

  SDE_LOG_INFO("Initializing Application...");

  // Init Window
  if(m_Window = std::make_unique<Window>(width, height, appName); !m_Window)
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

  if(m_Renderer = std::make_unique<Renderer>(m_VulkanApp); !m_Renderer)
  {
    SDE_ASSERT_CRITICAL(false, "Failed To Initialize Renderer!");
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

    m_Renderer->DrawFrame();
  }
}

void Application::Quit()
{
  m_VulkanApp->Destroy();

  SDE_LOG_INFO("Quiting Application...");
  SDL_Quit();
}
} // namespace SodaEngine
