#pragma once

#include "API/VKLogicalDevice.h"

struct VkShaderModule_T;
typedef VkShaderModule_T *VkShaderModule;

namespace Flat
{
// @NOTE: DO NOT change the order of this enum.
// Their numbers reflect the shaderc_shader_kind enum numbers
enum class ShaderType
{
  Vertex,
  Fragment,
  Compute,
  Geometry,
  TessControl,
  TessEvaluation,
};

struct Shader
{
  ShaderType Type;
  VkShaderModule ShaderModule = nullptr;
  std::string ShaderPath;
};

class ShaderManager
{
private:
  static std::string ReadFile(const std::string &filepath);

public:
  static Shader CreateShader(const std::unique_ptr<VKLogicalDevice> &device,
                             const std::string &shaderPath, ShaderType type);

  static void Destroy();
};
} // namespace Flat
