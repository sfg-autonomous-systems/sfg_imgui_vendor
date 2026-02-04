cmake_minimum_required(VERSION 3.8)
project(sfg_imgui_vendor)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

cmake_policy(SET CMP0072 NEW)

# ########################################################################################################
# Find dependencies.                                                                                     #
# ########################################################################################################
find_package(ament_cmake REQUIRED)
find_package(OpenGL REQUIRED)
find_package(SDL2 REQUIRED)
find_package(sfg_utils REQUIRED)

find_library(UUID_LIBRARY NAMES uuid)

include(CMakePackageConfigHelpers)
include(FetchContent)
include(GNUInstallDirs)

FetchContent_Declare(
  imgui
  GIT_REPOSITORY "https://github.com/ocornut/imgui.git"
  GIT_TAG "v1.92.3"
  GIT_SHALLOW TRUE
)
FetchContent_Populate(imgui)

FetchContent_Declare(
  imguizmo
  GIT_REPOSITORY "https://github.com/CedricGuillemet/ImGuizmo.git"
  GIT_TAG "master"
  GIT_SHALLOW TRUE
)
FetchContent_Populate(imguizmo)

FetchContent_Declare(
  stduuid
  GIT_REPOSITORY "https://github.com/mariusbancila/stduuid.git"
  GIT_TAG v1.2.3
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(stduuid)
target_compile_definitions(stduuid INTERFACE UUID_SYSTEM_GENERATOR)

# ########################################################################################################
# Add nodes and libraries.                                                                               #
# ########################################################################################################
sfg_utils__add_library("${PROJECT_NAME}"
  SOURCES
  "${imgui_SOURCE_DIR}/imgui.cpp"
  "${imgui_SOURCE_DIR}/imgui_demo.cpp"
  "${imgui_SOURCE_DIR}/imgui_draw.cpp"
  "${imgui_SOURCE_DIR}/imgui_tables.cpp"
  "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
  "${imgui_SOURCE_DIR}/backends/imgui_impl_sdl2.cpp"
  "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
  "${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp"
  "${imguizmo_SOURCE_DIR}/ImGuizmo.cpp"
  "${imguizmo_SOURCE_DIR}/ImSequencer.cpp"
  "src/gui_element.cpp"
  "src/disabled_guard.cpp"
  "src/main_window.cpp"
  ADDITIONAL_INCLUDE_DIRS
  "${imgui_SOURCE_DIR}"
  "${imguizmo_SOURCE_DIR}"
  SYSTEM_DEPENDENCIES
  PUBLIC
  OpenGL::GL
  SDL2::SDL2
  PRIVATE
  stduuid
  "${UUID_LIBRARY}"
  EXPORT_DEPENDENCIES
  OpenGL
  SDL2
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)

  # The following line skips the linter which checks for copyrights.
  # Comment the line when a copyright and license is added to all source files.
  set(ament_cmake_copyright_FOUND TRUE)

  # The following line skips cpplint (only works in a git repo).
  # Comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files.
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()