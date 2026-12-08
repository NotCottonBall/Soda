#pragma once

#include "Logger.hpp"

#define SD_ASSERT(x, ...)                                                      \
  do                                                                           \
  {                                                                            \
    if(!(x))                                                                   \
    {                                                                          \
      SD_LOG_CRITICAL("[Assert] " __VA_ARGS__);                                \
      std::abort();                                                            \
    }                                                                          \
  } while(0)
