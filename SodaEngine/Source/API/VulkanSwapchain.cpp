#include <SodaEnginePCH.hpp>

#include <algorithm>
#include <cstdint>
#include <string>

#include <volk.h>

#include <vk_mem_alloc.h>
#include <vulkan/vulkan_core.h>

#include "App/VulkanApp.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "VulkanSwapchain.hpp"

namespace SodaEngine
{
VulkanSwapchain::VulkanSwapchain(uint32_t width, uint32_t height,
                                 VulkanAppResources& vulkanAppResources)
    : m_Width(width), m_Height(height)
{
  SDE_ASSERT_CRITICAL(CreateSawpchain(vulkanAppResources),
                      "Failed To Create VulkanSwapchain!");
  SDE_LOG_INFO("Successfully Created VulkanSwapchain!");
}

VulkanSwapchain::~VulkanSwapchain()
{
  if(!m_SwapchainImageViews.empty() || !m_RenderCompleteSemaphore.empty() ||
     m_Swapchain || m_DepthBufferImageView)
    SDE_ASSERT(false, "Cannot Destroy VulkanSwapchain. Resources Weren't "
                      "Destroyed Correctly!");
}

void VulkanSwapchain::DestroySwapchain(VulkanAppResources& vulkanAppResources)
{
  for(const auto& scImgViews : m_SwapchainImageViews)
    vkDestroyImageView(vulkanAppResources.LogicalDevice->Get(), scImgViews,
                       nullptr);
  m_SwapchainImageViews.clear();

  for(const auto& semaphore : m_RenderCompleteSemaphore)
    vkDestroySemaphore(vulkanAppResources.LogicalDevice->Get(), semaphore,
                       nullptr);
  m_RenderCompleteSemaphore.clear();

  if(m_Swapchain)
  {
    vkDestroySwapchainKHR(vulkanAppResources.LogicalDevice->Get(), m_Swapchain,
                          nullptr);
    m_Swapchain = nullptr;
  }

  if(m_DepthBufferImageView)
  {
    vkDestroyImageView(vulkanAppResources.LogicalDevice->Get(),
                       m_DepthBufferImageView, nullptr);
    vmaDestroyImage(vulkanAppResources.VMA->Get(), m_DepthBufferImage,
                    m_DepthBufferImageAllocation);
    m_DepthBufferImageView = nullptr;
  }
}

bool VulkanSwapchain::CreateSawpchain(VulkanAppResources& vulkanAppResources)
{
  VkSurfaceCapabilitiesKHR surfaceCapabilities{};
  if(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
         vulkanAppResources.PhysicalDevice->Get(),
         vulkanAppResources.Surface->Get(), &surfaceCapabilities) != VK_SUCCESS)
  {
    SDE_LOG_CRITICAL("Failed To Get Physical Device Surface Capabilities!");
    return false;
  }

  uint32_t requestedImageCount =
      std::max(2u, surfaceCapabilities.minImageCount);
  if(surfaceCapabilities.maxImageCount > 0)
  {
    requestedImageCount =
        std::min(requestedImageCount, surfaceCapabilities.maxImageCount);
  }

  VkSwapchainCreateInfoKHR swapchainCreateInfo{
      .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .surface = vulkanAppResources.Surface->Get(),
      .minImageCount = requestedImageCount,
      .imageFormat =
          static_cast<VkFormat>(VulkanApp::GetSpwanchainImageFormat()),
      .imageColorSpace = VK_COLORSPACE_SRGB_NONLINEAR_KHR,
      .imageExtent{.width = m_Width, .height = m_Height},
      .imageArrayLayers = 1,
      .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
      .preTransform = surfaceCapabilities.currentTransform,
      .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
      .presentMode = VK_PRESENT_MODE_FIFO_KHR,
  };

  if(vkCreateSwapchainKHR(vulkanAppResources.LogicalDevice->Get(),
                          &swapchainCreateInfo, nullptr, &m_Swapchain))
  {
    SDE_LOG_CRITICAL("Failed To Create A VulkanSwapchain!");
    return false;
  }

  // Creating Images And ImageViews
  uint32_t imagesCount = 0;
  vkGetSwapchainImagesKHR(vulkanAppResources.LogicalDevice->Get(), m_Swapchain,
                          &imagesCount, nullptr);
  m_SwapchainImages.resize(imagesCount);
  vkGetSwapchainImagesKHR(vulkanAppResources.LogicalDevice->Get(), m_Swapchain,
                          &imagesCount, m_SwapchainImages.data());
  m_SwapchainImageViews.resize(imagesCount);

  for(int i = 0; i < m_SwapchainImages.size(); i++)
  {
    VkImageViewCreateInfo imgViewCreateInfo{
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = m_SwapchainImages[i],
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = static_cast<VkFormat>(VulkanApp::GetSpwanchainImageFormat()),
        .subresourceRange{
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1,
        },
    };

    if(vkCreateImageView(vulkanAppResources.LogicalDevice->Get(),
                         &imgViewCreateInfo, nullptr,
                         &m_SwapchainImageViews[i]) != VK_SUCCESS)
    {
      SDE_LOG_CRITICAL("Failed To Create VkImageView For Image Index: {}", i);
      return false;
    }
  }

  // Creating Semaphores
  m_RenderCompleteSemaphore.resize(m_SwapchainImages.size());
  for(int i = 0; i < m_RenderCompleteSemaphore.size(); i++)
  {
    VkSemaphoreCreateInfo createInfo{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    };
    if(vkCreateSemaphore(vulkanAppResources.LogicalDevice->Get(), &createInfo,
                         nullptr, &m_RenderCompleteSemaphore[i]))
    {
      SDE_LOG_CRITICAL("Failed To Create Semaphore At Index: {}", i);
    }
  }

  // Creating a Depth buffer
  VkImageCreateInfo depthBufferImageInfo{
      .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
      .imageType = VK_IMAGE_TYPE_2D,
      .format = static_cast<VkFormat>(VulkanApp::GetDepthBufferImageFormat()),
      .extent{.width = m_Width, .height = m_Height, .depth = 1},
      .mipLevels = 1,
      .arrayLayers = 1,
      .samples = VK_SAMPLE_COUNT_1_BIT,
      .tiling = VK_IMAGE_TILING_OPTIMAL,
      .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
      .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
  };

  VmaAllocationCreateInfo allocationInfo{
      .flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT,
      .usage = VMA_MEMORY_USAGE_AUTO,
  };
  if(vmaCreateImage(vulkanAppResources.VMA->Get(), &depthBufferImageInfo,
                    &allocationInfo, &m_DepthBufferImage,
                    &m_DepthBufferImageAllocation, nullptr) != VK_SUCCESS)
  {
    SDE_LOG_CRITICAL("Failed To Create Depth Buffer Image Through VMA!");
    return false;
  }

  VkImageViewCreateInfo dbImageViewInfo{
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .image = m_DepthBufferImage,
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = static_cast<VkFormat>(VulkanApp::GetDepthBufferImageFormat()),
      .subresourceRange{
          .aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT,
          .levelCount = 1,
          .layerCount = 1,
      },
  };
  if(vkCreateImageView(vulkanAppResources.LogicalDevice->Get(),
                       &dbImageViewInfo, nullptr, &m_DepthBufferImageView))
  {
    SDE_LOG_CRITICAL("Failed To Create Image View For Depth Buffer!");
    return false;
  }

  return true;
}

void VulkanSwapchain::Refresh(uint32_t width, uint32_t height,
                              VulkanAppResources& vulkanAppResources)
{
  DestroySwapchain(vulkanAppResources);
  m_Width = width, m_Height = height;
  CreateSawpchain(vulkanAppResources);
  m_Refresh = false;
}
} // namespace SodaEngine
