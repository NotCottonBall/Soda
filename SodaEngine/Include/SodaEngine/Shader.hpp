#pragma once

#include <string>

#include "API/VulkanLogicalDevice.hpp"

struct VkShaderModule_T;
typedef VkShaderModule_T* VkShaderModule;

namespace SodaEngine
{
enum class ShaderType
{
  Unknown = 0,
  Vertex,
  Fragment,
};

static std::string ShaderTypeToString(ShaderType type)
{
  switch(type)
  {
  case ShaderType::Unknown:
    return "Unknown";
  case ShaderType::Vertex:
    return "Vertex";
  case ShaderType::Fragment:
    return "Fragment";
  }
}

class Shader
{
private:
  ShaderType m_Type;
  VkShaderModule m_ShaderModule = nullptr;
  std::string m_Filepath;

  std::string m_EntryPoint = "";

private:
  std::string ReadFile();
  bool CreateShader(const VulkanLogicalDevice& logicalDevice);

public:
  Shader(const VulkanLogicalDevice& logicalDevice, ShaderType type,
         const std::string& path, const std::string& entryPoint = "main");
  ~Shader();

  void Destroy(const VulkanLogicalDevice& logicalDevice);

  // Getters
  VkShaderModule Get() const { return m_ShaderModule; }
  ShaderType GetType() const { return m_Type; }
  const std::string& GetFilepath() const { return m_Filepath; }
  const std::string& GetEntryPoint() const { return m_EntryPoint; }
};
} // namespace SodaEngine
