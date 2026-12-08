#pragma once
#include <memory>

#include <spdlog/spdlog.h>

namespace SodaEngine
{
class SDELogger
{
private:
  static std::shared_ptr<spdlog::logger> m_Logger;

public:
  static void Initialize();

  static std::shared_ptr<spdlog::logger> GetLogger() { return m_Logger; }
};
} // namespace SodaEngine

// @TODO: Add File, Function, Line to Warning, Error, Critical Logs
// Do That To Soda Client Logger as well
#define SDE_LOG_TRACE(...)                                                     \
  ::SodaEngine::SDELogger::GetLogger()->trace(__VA_ARGS__)
#define SDE_LOG_INFO(...)                                                      \
  ::SodaEngine::SDELogger::GetLogger()->info(__VA_ARGS__)
#define SDE_LOG_DEBUG(...)                                                     \
  ::SodaEngine::SDELogger::GetLogger()->debug(__VA_ARGS__)

#define SDE_LOG_WARNING(...)                                                   \
  ::SodaEngine::SDELogger::GetLogger()->log(                                   \
      spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION},                 \
      spdlog::level::warn, __VA_ARGS__)
#define SDE_LOG_ERROR(...)                                                     \
  ::SodaEngine::SDELogger::GetLogger()->log(                                   \
      spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION},                 \
      spdlog::level::err, __VA_ARGS__)
#define SDE_LOG_CRITICAL(...)                                                  \
  ::SodaEngine::SDELogger::GetLogger()->log(                                   \
      spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION},                 \
      spdlog::level::critical, __VA_ARGS__)
