cmake_minimum_required(VERSION 3.8)
project(sfg_imgui_vendor)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

cmake_policy(SET CMP0072 NEW)
cmake_policy(SET CMP0079 NEW)

# ########################################################################################################
# Find dependencies.                                                                                     #
# ########################################################################################################
find_package(ament_cmake REQUIRED)
find_package(magic_enum REQUIRED)
find_package(OpenGL REQUIRED)
find_package(PkgConfig REQUIRED)
find_package(SDL3 REQUIRED)
find_package(sfg_utils REQUIRED)

pkg_check_modules(UUID REQUIRED uuid)

set(IMGUI_DIR "${PROJECT_SOURCE_DIR}/third_party/imgui")
# The ImGuizmo submodule is pinned to a specific commit because the very next commit introduces C++20 features which break
# the build on older compilers...
set(IMGUIZMO_DIR "${PROJECT_SOURCE_DIR}/third_party/imguizmo")
set(STDUUID_DIR "${PROJECT_SOURCE_DIR}/third_party/stduuid")

function(shim_headers SOURCE_BASE_DIR DESTINATION_BASE_DIR)
  set(headers ${ARGN})

  foreach(relative_filepath ${headers})
    get_filename_component(relative_dir ${relative_filepath} DIRECTORY)
    file(MAKE_DIRECTORY "${DESTINATION_BASE_DIR}/${relative_dir}")
    configure_file("${SOURCE_BASE_DIR}/${relative_filepath}" "${DESTINATION_BASE_DIR}/${relative_filepath}" COPYONLY)
  endforeach()
endfunction()

set(SHIM_DIR "${CMAKE_CURRENT_BINARY_DIR}/shim")
set(NAMESPACE_DIR "${SHIM_DIR}/imgui")

shim_headers("${IMGUI_DIR}" "${NAMESPACE_DIR}"
  "imgui.h"
  "imconfig.h"
  "imgui_internal.h"
  "imstb_rectpack.h"
  "imstb_textedit.h"
  "imstb_truetype.h"
  "backends/imgui_impl_sdl3.h"
  "backends/imgui_impl_opengl3.h"
  "misc/cpp/imgui_stdlib.h"
)

shim_headers("${IMGUIZMO_DIR}" "${NAMESPACE_DIR}"
  "ImGuizmo.h"
)

# ########################################################################################################
# Add nodes and libraries.                                                                               #
# ########################################################################################################
sfg_utils__add_library("${PROJECT_NAME}"
  SOURCES
  "${IMGUI_DIR}/imgui.cpp"
  "${IMGUI_DIR}/imgui_demo.cpp"
  "${IMGUI_DIR}/imgui_draw.cpp"
  "${IMGUI_DIR}/imgui_tables.cpp"
  "${IMGUI_DIR}/imgui_widgets.cpp"
  "${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
  "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp"
  "${IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp"
  "${IMGUIZMO_DIR}/ImGuizmo.cpp"
  "src/gui_element.cpp"
  "src/disabled_guard.cpp"
  "src/main_window.cpp"
  "src/push_id_guard.cpp"
  ADDITIONAL_INCLUDE_DIRS
  PUBLIC
  "${SHIM_DIR}"
  PRIVATE
  "${NAMESPACE_DIR}"
  "${NAMESPACE_DIR}/backends"
  "${NAMESPACE_DIR}/misc/cpp"
  SYSTEM
  "${STDUUID_DIR}"
  "${STDUUID_DIR}/include"
  SYSTEM_DEPENDENCIES
  PUBLIC
  magic_enum::magic_enum
  OpenGL::GL
  SDL3::SDL3
  PRIVATE
  ${UUID_LIBRARIES}
  EXPORT_DEPENDENCIES
  magic_enum
  OpenGL
  SDL3
)

# Enable the libuuid based uuids::uuid_system_generator of stduuid.
target_compile_definitions("${PROJECT_NAME}" PRIVATE UUID_SYSTEM_GENERATOR)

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