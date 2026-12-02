# Settings Dirs
set(FETCHCONTENT_BASE_DIR
  "${CMAKE_SOURCE_DIR}/.deps"
  CACHE PATH "FetchContent Dependency Storage"
)

include(FetchContent)

# Reuse existing dependencies
if(EXISTS "${FETCHCONTENT_BASE_DIR}/sdl3-src/CMakeLists.txt")
  set(FETCHCONTENT_SOURCE_DIR_SDL3
    "${FETCHCONTENT_BASE_DIR}/sdl3-src")
endif()

if(EXISTS "${FETCHCONTENT_BASE_DIR}/glm-src/CMakeLists.txt")
  set(FETCHCONTENT_SOURCE_DIR_GLM
    "${FETCHCONTENT_BASE_DIR}/glm-src")
endif()

if(EXISTS "${FETCHCONTENT_BASE_DIR}/spdlog-src/CMakeLists.txt")
  set(FETCHCONTENT_SOURCE_DIR_SPDLOG
    "${FETCHCONTENT_BASE_DIR}/spdlog-src")
endif()

if(EXISTS "${FETCHCONTENT_BASE_DIR}/vma-src/CMakeLists.txt")
  set(FETCHCONTENT_SOURCE_DIR_VMA
    "${FETCHCONTENT_BASE_DIR}/vma-src")
endif()

# Fetching
FetchContent_Declare(
  SDL3
  GIT_REPOSITORY  https://github.com/libsdl-org/SDL.git
  GIT_TAG         release-3.4.20
)
set(SDL_INSTALL ON CACHE BOOL "Install SDL3 with SodaEngine")
FetchContent_MakeAvailable(SDL3)

FetchContent_Declare(
  glm
  GIT_REPOSITORY  https://github.com/g-truc/glm.git
  GIT_TAG         1.0.3
)
set(GLM_BUILD_INSTALL ON CACHE BOOL "Install glm with SodaEngine")
FetchContent_MakeAvailable(glm)

FetchContent_Declare(
  spdlog
  GIT_REPOSITORY  https://github.com/gabime/spdlog.git
  GIT_TAG         v1.17.0
)
set(SPDLOG_INSTALL ON CACHE BOOL "Install spdlog with SodaEngine")
FetchContent_MakeAvailable(spdlog)

FetchContent_Declare(
  VMA
  GIT_REPOSITORY  https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator.git
  GIT_TAG         v3.5.0
)
set(VMA_ENABLE_INSTALL ON CACHE BOOL "Install VMA with SodaEngine")
FetchContent_MakeAvailable(VMA)
