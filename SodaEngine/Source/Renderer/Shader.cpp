#include <SodaEnginePCH.hpp>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include <shaderc/env.h>
#include <shaderc/shaderc.h>
#include <shaderc/shaderc.hpp>
#include <shaderc/status.h>

#include "API/VulkanLogicalDevice.hpp"
#include "App/VulkanApp.hpp"
#include "Logging/EngineLogger.hpp"
#include "Logging/SDEAssert.hpp"
#include "SodaEngine/Application.hpp"
#include <SodaEngine/Shader.hpp>

namespace SodaEngine
{
// Helpers
shaderc_shader_kind SodaShaderTypeToShaderc(ShaderType type)
{
  switch(type)
  {
  case ShaderType::Unknown:
    SDE_LOG_ERROR("Shader Type Is Unknown");
    break;
  case ShaderType::Vertex:
    return shaderc_vertex_shader;
    break;
  case ShaderType::Fragment:
    return shaderc_fragment_shader;
    break;
  }
  SDE_ASSERT_CRITICAL(
      false, "Failed To Convert Soda ShaderType To shaderc_shader_kind");
}

Shader::Shader(const VulkanLogicalDevice& logicalDevice, ShaderType type,
               const std::string& path, const std::string& entryPoint)
    : m_Type(type), m_Filepath(path), m_EntryPoint(entryPoint)
{
  SDE_ASSERT_CRITICAL(CreateShader(logicalDevice),
                      "Failed To Create Shader At Path: {}", m_Filepath);
  SDE_LOG_INFO("Successfully Created Shader At Path: {}", m_Filepath);
}

Shader::~Shader()
{
  SDE_ASSERT(
      !m_ShaderModule,
      "Cannot Destroy Shader At {}. Resources Weren't Destroyed Correctly!",
      m_Filepath);
}

void Shader::Destroy(const VulkanLogicalDevice& logicalDevice)
{
  vkDestroyShaderModule(logicalDevice.Get(), m_ShaderModule, nullptr);
  m_ShaderModule = nullptr;
}

bool Shader::CreateShader(const VulkanLogicalDevice& logicalDevice)
{
  const std::string source = ReadFile();
  if(source.empty())
  {
    SDE_LOG_ERROR("No Shader Found At The Given Path: {}. Check If The "
                  "Filepath Is Correct!",
                  m_Filepath);
    return false;
  }

  SDE_LOG_INFO("Compiling Shader: {}", m_Filepath);
  shaderc::Compiler compiler;
  shaderc::CompileOptions options;
  options.SetTargetEnvironment(shaderc_target_env_vulkan,
                               shaderc_env_version_vulkan_1_4);
  options.SetTargetSpirv(shaderc_spirv_version_1_6);
#ifdef SD_DEBUG
  options.SetOptimizationLevel(shaderc_optimization_level_zero);
#else
  options.SetOptimizationLevel(shaderc_optimization_level_performance);
#endif
  shaderc::SpvCompilationResult result = compiler.CompileGlslToSpv(
      source, SodaShaderTypeToShaderc(m_Type), m_Filepath.c_str(), options);

  if(result.GetCompilationStatus() != shaderc_compilation_status_success)
  {
    SDE_LOG_ERROR("Failed To Compile Shader: {}. Cause: {}", m_Filepath,
                  result.GetErrorMessage());
    return false;
  }

  const size_t shaderSize = (result.end() - result.begin()) * sizeof(uint32_t);
  VkShaderModuleCreateInfo shaderModuleInfo{
      .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
      .codeSize = shaderSize,
      .pCode = result.begin(),
  };

  if(vkCreateShaderModule(logicalDevice.Get(), &shaderModuleInfo, nullptr,
                          &m_ShaderModule) != VK_SUCCESS)
  {
    SDE_LOG_CRITICAL("Failed To Create A VkShaderModule!");
    return false;
  }

  return true;
}

std::string Shader::ReadFile()
{
  std::ifstream file(m_Filepath);
  if(file.is_open())
  {
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
  }
  return std::string();
}
} // namespace SodaEngine
