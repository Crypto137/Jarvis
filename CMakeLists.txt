cmake_minimum_required(VERSION 3.20)
project(jarvis LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")  # static CRT: no runtime DLLs next to the game

set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/imgui" CACHE PATH "Dear ImGui checkout")
set(MINHOOK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/minhook" CACHE PATH "MinHook checkout")

set(GAME_VERSION "0" CACHE STRING "Target game version")

add_subdirectory("${MINHOOK_DIR}")

add_library(jarvis SHARED
  src/dllmain.cpp
  src/Gazillion/Core/CommandLineArgs.cpp
  src/GUI/GuiImpl.cpp
  src/GUI/GuiTabs.cpp
  src/GUI/Tabs/About.cpp
  src/GUI/Tabs/Core.cpp
  src/GUI/Tabs/Dashboard.cpp
  src/GUI/Tabs/Game.cpp
  src/GUI/Tabs/GameDatabase.cpp
  src/GUI/Tabs/Logging.cpp
  src/GUI/Tabs/XmlConfig.cpp
  src/Hooks/ClientAppWrapper.cpp
  src/Hooks/Hooks.cpp
  src/Hooks/HookUtils.cpp
  src/Hooks/ImGuiBridge.cpp
  src/Hooks/PakFileSystemWrapper.cpp
  src/Hooks/UnrealWrapper.cpp
  src/Hooks/VersionInfo.cpp
  src/Hooks/WinApiWrapper.cpp
  ${IMGUI_DIR}/imgui.cpp
  ${IMGUI_DIR}/imgui_draw.cpp
  ${IMGUI_DIR}/imgui_tables.cpp
  ${IMGUI_DIR}/imgui_widgets.cpp
  ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
  ${IMGUI_DIR}/backends/imgui_impl_dx9.cpp
)

# The game imports DirectInput8Create from dinput8.dll, so this DLL is named dinput8.dll.
set_target_properties(jarvis PROPERTIES OUTPUT_NAME dinput8 PREFIX "")

target_include_directories(jarvis PRIVATE
  src
  ${IMGUI_DIR}
  ${IMGUI_DIR}/backends
  ${MINHOOK_DIR}/include
)

target_compile_definitions(jarvis PRIVATE
  UNICODE
  _UNICODE
  WIN32_LEAN_AND_MEAN
  NOMINMAX
  GAME_VERSION=${GAME_VERSION}
)

target_link_libraries(jarvis PRIVATE
  d3d9
  dwmapi
  user32
  gdi32
  minhook
)
