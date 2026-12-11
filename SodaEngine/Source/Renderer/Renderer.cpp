#include <SodaEnginePCH.hpp>

#include <cstdint>
#include <memory>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VulkanQueue.hpp"
#include "API/VulkanSwapchain.hpp"
#include "App/VulkanApp.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "Renderer.hpp"
#include "Renderer/Synchronizer.hpp"
#include "SodaEngine/Application.hpp"

namespace SodaEngine
{
Renderer::Renderer(std::unique_ptr<VulkanApp>& vulkanApp)
    : m_VulkanApp(vulkanApp)
{
  SDE_ASSERT_CRITICAL(
      m_VulkanApp,
      "Vulkan App Must Be Initialized Before Initilizing The Renderer");

  SDE_ASSERT_CRITICAL(Initialize(), "Failed To Initialize Renderer!");
  SDE_LOG_INFO("Successfully Initialized Renderer!");
}

Renderer::~Renderer() {}

void Renderer::Destroy() {}

bool Renderer::Initialize() { return true; }

void Renderer::DrawFrame()
{
  VulkanSwapchain& swapchain = *m_VulkanApp->GetResources().Swapchain;

  if(swapchain.DoesRequiresRefresh())
  {
    vkDeviceWaitIdle(m_VulkanApp->GetResources().LogicalDevice->Get());
    swapchain.Refresh(Application::Get().GetWindow()->GetWidth(),
                      Application::Get().GetWindow()->GetHeight(),
                      m_VulkanApp->GetResources());
  }

  uint32_t frameResIndex =
      m_Values.FrameIndex++ % SynchronizerSettings::MaxFramesInFlight;
  uint64_t frameSignalValue = m_Values.NextSignalValue++;
  uint64_t frameWaitValue =
      frameSignalValue - SynchronizerSettings::MaxFramesInFlight;

  VkSemaphoreWaitInfo semaphoreWaitInfo{
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO,
      .semaphoreCount = 1,
      .pSemaphores =
          &m_VulkanApp->GetResources().Synchronizer->GetTimelineSemaphoer(),
      .pValues = &frameWaitValue,
  };
  vkWaitSemaphores(m_VulkanApp->GetResources().LogicalDevice->Get(),
                   &semaphoreWaitInfo, UINT64_MAX);

  FrameResources& frameResource =
      m_VulkanApp->GetResources().Synchronizer->GetFrameResources().at(
          frameResIndex);
  vkResetCommandPool(m_VulkanApp->GetResources().LogicalDevice->Get(),
                     frameResource.CommandPool, 0);

  VkSemaphore imageAcquiredSem = frameResource.ImageAcquiredSemaphore;
  uint32_t imageAcquiredIndex = 0;
  VkResult imageAcquireRes = vkAcquireNextImageKHR(
      m_VulkanApp->GetResources().LogicalDevice->Get(), swapchain.Get(),
      UINT64_MAX, imageAcquiredSem, VK_NULL_HANDLE, &imageAcquiredIndex);

  if(imageAcquireRes == VK_ERROR_OUT_OF_DATE_KHR)
  {
    swapchain.RefreshNextFrame();
    return;
  }
  else if(imageAcquireRes == VK_SUBOPTIMAL_KHR)
  {
    swapchain.RefreshNextFrame();
  }

  VkCommandBufferBeginInfo cmdBufbeginInfo{
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
      .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
  };
  vkBeginCommandBuffer(frameResource.CommandBuffer, &cmdBufbeginInfo);

  std::vector<VkImageMemoryBarrier2> imageMemoryBarriers{
      {
          .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
          .srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
          .srcAccessMask = 0,
          .dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
          .dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
          .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
          .newLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
          .image = m_VulkanApp->GetResources()
                       .Swapchain->GetSwapchainImage()[imageAcquiredIndex],
          .subresourceRange{
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .baseMipLevel = 0,
              .levelCount = 1,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      },
      {
          .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
          .srcStageMask = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
          .srcAccessMask = 0,
          .dstStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                          VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
          .dstAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
          .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
          .newLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
          .image = swapchain.GetDepthBufferImage(),
          .subresourceRange{
              .aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT,
              .baseMipLevel = 0,
              .levelCount = 1,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      },
  };

  VkDependencyInfo dependencyInfo{
      .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
      .imageMemoryBarrierCount =
          static_cast<uint32_t>(imageMemoryBarriers.size()),
      .pImageMemoryBarriers = imageMemoryBarriers.data(),
  };
  vkCmdPipelineBarrier2(frameResource.CommandBuffer, &dependencyInfo);

  VkRenderingAttachmentInfo colorAttachmentInfo{
      .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
      .imageView = swapchain.GetSwapchainImageViews().at(imageAcquiredIndex),
      .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
      .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
      .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
      .clearValue{.color{0.01f, 0.01f, 0.01f, 1.0f}},
  };
  VkRenderingAttachmentInfo depthAttachmentInfo{
      .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
      .imageView = swapchain.GetDepthBufferImageView(),
      .imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
      .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
      .storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
      .clearValue{.depthStencil{1.0f, 0}},
  };

  VkRenderingInfo renderingInfo{
      .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
      .renderArea{
          .offset{.x = 0, .y = 0},
          .extent{
              .width = swapchain.GetWidth(),
              .height = swapchain.GetHeight(),
          },
      },
      .layerCount = 1,
      .colorAttachmentCount = 1,
      .pColorAttachments = &colorAttachmentInfo,
      .pDepthAttachment = &depthAttachmentInfo,
  };

  vkCmdBeginRendering(frameResource.CommandBuffer, &renderingInfo);
  {
    VkViewport viewport{
        .x = 0,
        .y = 0,
        .width = static_cast<float>(swapchain.GetWidth()),
        .height = static_cast<float>(swapchain.GetHeight()),
    };
    vkCmdSetViewport(frameResource.CommandBuffer, 0, 1, &viewport);

    VkRect2D scissorRect{
        .offset{.x = 0, .y = 0},
        .extent{.width = swapchain.GetWidth(), .height = swapchain.GetHeight()},
    };
    vkCmdSetScissor(frameResource.CommandBuffer, 0, 1, &scissorRect);

    vkCmdBindPipeline(frameResource.CommandBuffer,
                      VK_PIPELINE_BIND_POINT_GRAPHICS,
                      m_VulkanApp->GetResources().Pipeline->Get());

    vkCmdDraw(frameResource.CommandBuffer, 3, 1, 0, 0);
  }
  vkCmdEndRendering(frameResource.CommandBuffer);

  VkImageMemoryBarrier2 imgMemoryBarrier{
      .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
      .srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
      .srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
      .dstStageMask = VK_PIPELINE_STAGE_2_NONE,
      .dstAccessMask = 0,
      .oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
      .newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
      .image = swapchain.GetSwapchainImage().at(imageAcquiredIndex),
      .subresourceRange{
          .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
          .baseMipLevel = 0,
          .levelCount = 1,
          .baseArrayLayer = 0,
          .layerCount = 1,
      },
  };
  VkDependencyInfo depInfoPresent{
      .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
      .imageMemoryBarrierCount = 1,
      .pImageMemoryBarriers = &imgMemoryBarrier,
  };
  vkCmdPipelineBarrier2(frameResource.CommandBuffer, &depInfoPresent);

  vkEndCommandBuffer(frameResource.CommandBuffer);

  // Semawhores
  VkSemaphoreSubmitInfo colorOutputSemaphoreSubmitInfo{
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
      .semaphore = imageAcquiredSem,
      .stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
  };

  std::vector<VkSemaphoreSubmitInfo> signalSemaphores{
      {
          .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
          .semaphore =
              swapchain.GetRenderCompleteSemaphores()[imageAcquiredIndex],
          .stageMask = VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
      },
      {
          .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
          .semaphore =
              m_VulkanApp->GetResources().Synchronizer->GetTimelineSemaphoer(),
          .value = frameSignalValue,
          .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
      },
  };

  // Submission
  VkCommandBufferSubmitInfo cmdBufSubmitInfo{
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
      .commandBuffer = frameResource.CommandBuffer,
  };
  VkSubmitInfo2 submitInfo{
      .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
      .waitSemaphoreInfoCount = 1,
      .pWaitSemaphoreInfos = &colorOutputSemaphoreSubmitInfo,
      .commandBufferInfoCount = 1,
      .pCommandBufferInfos = &cmdBufSubmitInfo,
      .signalSemaphoreInfoCount =
          static_cast<uint32_t>(signalSemaphores.size()),
      .pSignalSemaphoreInfos = signalSemaphores.data(),
  };
  vkQueueSubmit2(m_VulkanApp->GetResources()
                     .Queue->GetQueueOfType(QueueFamilyType::Graphics)
                     .Queue,
                 1, &submitInfo, VK_NULL_HANDLE);

  // FINALLY... PRESENT
  VkPresentInfoKHR presentInfo{
      .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
      .waitSemaphoreCount = 1,
      .pWaitSemaphores =
          &swapchain.GetRenderCompleteSemaphores().at(imageAcquiredIndex),
      .swapchainCount = 1,
      .pSwapchains = &swapchain.GetHandle(),
      .pImageIndices = &imageAcquiredIndex,
      .pResults = nullptr,
  };
  vkQueuePresentKHR(m_VulkanApp->GetResources()
                        .Queue->GetQueueOfType(QueueFamilyType::Graphics)
                        .Queue,
                    &presentInfo);
}
} // namespace SodaEngine