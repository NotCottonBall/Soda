#pragma once

#include <memory>

#include "App/VulkanApp.hpp"
#include "Renderer/Synchronizer.hpp"

namespace SodaEngine
{
struct RendererValues
{
  uint32_t FrameIndex = 0;
  uint32_t NextSignalValue = SynchronizerSettings::MaxFramesInFlight + 1;
};

class Renderer
{
private:
  RendererValues m_Values;
  std::unique_ptr<VulkanApp>& m_VulkanApp;

private:
  bool Initialize();

public:
  Renderer(std::unique_ptr<VulkanApp>& swapchain);
  ~Renderer();

  void Destroy();

  void DrawFrame();
};
} // namespace SodaEngine