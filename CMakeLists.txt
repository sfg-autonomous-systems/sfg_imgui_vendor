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

include(FetchContent)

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

  # We have to pin this specific commit because the very next commit introduces C++20 features which break the build on older compilers...
  GIT_TAG "a15acd87a3f3241a29ea1363ceafc680dca3a96b"
)
FetchContent_Populate(imguizmo)

FetchContent_Declare(
  stduuid
  GIT_REPOSITORY "https://github.com/mariusbancila/stduuid.git"
  GIT_TAG v1.2.3
  GIT_SHALLOW TRUE
)

# Only populate stduuid instead of adding it as a subproject, because its install rules would install the bundled gsl/
# headers into this package. stduuid is header-only and only used privately.
FetchContent_Populate(stduuid)

set(SHIM_DIR "${CMAKE_CURRENT_BINARY_DIR}/shim")
set(NAMESPACE_DIR "${SHIM_DIR}/imgui")

function(shim_headers SOURCE_BASE_DIR DESTINATION_BASE_DIR)
  set(headers ${ARGN})

  foreach(relative_filepath ${headers})
    get_filename_component(relative_dir ${relative_filepath} DIRECTORY)
    file(MAKE_DIRECTORY "${DESTINATION_BASE_DIR}/${relative_dir}")
    configure_file("${SOURCE_BASE_DIR}/${relative_filepath}" "${DESTINATION_BASE_DIR}/${relative_filepath}" COPYONLY)
  endforeach()
endfunction()

shim_headers("${imgui_SOURCE_DIR}" "${NAMESPACE_DIR}"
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

shim_headers("${imguizmo_SOURCE_DIR}" "${NAMESPACE_DIR}"
  "ImGuizmo.h"
)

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
  "${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp"
  "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
  "${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp"
  "${imguizmo_SOURCE_DIR}/ImGuizmo.cpp"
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
  "${stduuid_SOURCE_DIR}"
  "${stduuid_SOURCE_DIR}/include"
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