#include <FlatPCH.h>

#include <fstream>
#include <memory>
#include <shaderc/shaderc.h>
#include <shaderc/status.h>
#include <sstream>
#include <string>

#include <shaderc/env.h>
#include <shaderc/shaderc.hpp>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VKLogicalDevice.h"
#include "Core/FLog.h"
#include "Shader.h"

namespace Flat
{
Shader ShaderManager::CreateShader(
    const std::unique_ptr<VKLogicalDevice> &device,
    const std::string &shaderPath, ShaderType type)
{
  Shader shaderModule{};
  shaderModule.ShaderPath = shaderPath;
  shaderModule.Type = type;

  const std::string source = ReadFile(shaderPath);
  if(source.empty())
  {
    FLogError("No Shader Found At The Given Path: " + shaderPath +
              ". Check If The Filepath Is Correct...");
    return {.ShaderModule = nullptr};
  }

  FLog("Compiling Shader: " + shaderPath);
  shaderc::Compiler compiler;
  shaderc::CompileOptions options;
  options.SetTargetEnvironment(shaderc_target_env_vulkan,
                               shaderc_env_version_vulkan_1_4);
  options.SetTargetSpirv(shaderc_spirv_version_1_6);
#ifdef F_DEBUG
  options.SetOptimizationLevel(shaderc_optimization_level_zero);
#else
  options.SetOptimizationLevel(shaderc_optimization_level_performance);
#endif
  shaderc::SpvCompilationResult result =
      compiler.CompileGlslToSpv(source, static_cast<shaderc_shader_kind>(type),
                                shaderPath.c_str(), options);

  if(result.GetCompilationStatus() != shaderc_compilation_status_success)
  {
    FLogError("Failed To Compile Shader: " + shaderPath +
              ". Cause: " + result.GetErrorMessage());
    return {.ShaderModule = nullptr};
  }

  const size_t shaderSize = (result.end() - result.begin()) * sizeof(uint32_t);
  VkShaderModuleCreateInfo shaderModuleInfo{
      .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
      .codeSize = shaderSize,
      .pCode = result.begin(),
  };

  if(vkCreateShaderModule(device->Get(), &shaderModuleInfo, nullptr,
                          &shaderModule.ShaderModule) != VK_SUCCESS)
  {
    FLogError("Failed To Create A VkShaderModule...");
    return {.ShaderModule = nullptr};
  }

  return shaderModule;
}

std::string ShaderManager::ReadFile(const std::string &filepath)
{
  std::ifstream file(filepath);
  if(file.is_open())
  {
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
  }
  return std::string();
}
} // namespace Flat
