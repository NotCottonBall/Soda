#pragma once

#include <cstdint>
#include <vector>

struct VkSwapchainKHR_T;
typedef VkSwapchainKHR_T* VkSwapchainKHR;
struct VkImage_T;
typedef VkImage_T* VkImage;
struct VkImageView_T;
typedef VkImageView_T* VkImageView;
struct VkSemaphore_T;
typedef VkSemaphore_T* VkSemaphore;
struct VmaAllocation_T;
typedef VmaAllocation_T* VmaAllocation;

namespace SodaEngine
{
// SodaEngine Forward Declares
struct VulkanAppResources;

class VulkanSwapchain
{
private:
  bool m_Refresh;

  uint32_t m_Width;
  uint32_t m_Height;

  VkSwapchainKHR m_Swapchain;
  std::vector<VkImage> m_SwapchainImages;
  std::vector<VkImageView> m_SwapchainImageViews;
  std::vector<VkSemaphore> m_RenderCompleteSemaphore;

  VkImage m_DepthBufferImage = nullptr;
  VkImageView m_DepthBufferImageView = nullptr;
  VmaAllocation m_DepthBufferImageAllocation = nullptr;

private:
  bool CreateSawpchain(VulkanAppResources& vulkanAppResources);

public:
  VulkanSwapchain(uint32_t width, uint32_t height,
                  VulkanAppResources& vulkanAppResources);
  ~VulkanSwapchain();

  void Refresh(uint32_t width, uint32_t height,
               VulkanAppResources& vulkanAppResources);

  void DestroySwapchain(VulkanAppResources& vulkanAppResources);

  // Getters
  const bool DoesRequiresRefresh() const { return m_Refresh; }

  const uint32_t GetWidth() const { return m_Width; }
  const uint32_t GetHeight() const { return m_Height; }

  VkSwapchainKHR Get() { return m_Swapchain; }
  const VkSwapchainKHR& GetHandle() const { return m_Swapchain; }

  std::vector<VkImage>& GetSwapchainImage() { return m_SwapchainImages; }
  const std::vector<VkImage>& GetSwapchainImage() const
  {
    return m_SwapchainImages;
  }
  std::vector<VkImageView>& GetSwapchainImageViews()
  {
    return m_SwapchainImageViews;
  }
  const std::vector<VkImageView>& GetSwapchainImageViews() const
  {
    return m_SwapchainImageViews;
  }

  std::vector<VkSemaphore>& GetRenderCompleteSemaphores()
  {
    return m_RenderCompleteSemaphore;
  }

  VkImage GetDepthBufferImage() const { return m_DepthBufferImage; }
  VkImageView GetDepthBufferImageView() const { return m_DepthBufferImageView; }

  // Setters
  inline void RefreshNextFrame() { m_Refresh = true; }
};
} // namespace SodaEngine
