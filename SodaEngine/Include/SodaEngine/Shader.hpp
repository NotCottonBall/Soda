#pragma once

#include <string>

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

class Shader
{
private:
  ShaderType m_Type;
  VkShaderModule m_ShaderModule = nullptr;
  std::string m_Filepath;

private:
  std::string ReadFile();
  bool CreateShader();

public:
  Shader(ShaderType type, const std::string& path);
  ~Shader();

  void Destroy();

  // Getters
  VkShaderModule Get() const { return m_ShaderModule; }
  ShaderType GetType() const { return m_Type; }
  const std::string& GetFilepath() const { return m_Filepath; }
};
} // namespace SodaEngine
