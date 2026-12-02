# Settings Dirs
set(FETCHCONTENT_BASE_DIR
  "${CMAKE_SOURCE_DIR}/.deps"
  CACHE PATH "FetchContent Dependency Storage"
)

include(FetchContent)

# Reuse existing dependencies
if(EXISTS "${FETCHCONTENT_BASE_DIR}/imgui-src/imgui.cpp")
  set(FETCHCONTENT_SOURCE_DIR_IMGUI
    "${FETCHCONTENT_BASE_DIR}/imgui-src")
endif()

# Fetching
FetchContent_Declare(
  imgui
  GIT_REPOSITORY  https://github.com/ocornut/imgui.git
  GIT_TAG         v1.93.0
)
FetchContent_MakeAvailable(imgui)
