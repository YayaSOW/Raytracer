cmake_minimum_required(VERSION 3.20)
project(raytracer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  lodepng
  GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
  GIT_TAG        7b2893e35891c0c85bee5595caafaf3c2044b409
)
FetchContent_GetProperties(lodepng)
if(NOT lodepng_POPULATED)
  FetchContent_Populate(lodepng)
endif()

add_library(lodepng STATIC ${lodepng_SOURCE_DIR}/lodepng.cpp)
target_include_directories(lodepng PUBLIC ${lodepng_SOURCE_DIR})

add_library(stb_image_write STATIC src/io/stb_impl.cpp)
target_include_directories(stb_image_write SYSTEM PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/third_party/stb
)

# Main executable
add_executable(raytracer
  src/main.cpp
  src/math/vector.cpp
  src/ray/ray.cpp
  src/geometry/plane.cpp
  src/geometry/sphere.cpp
  src/geometry/triangle.cpp
  src/scene/scene.cpp
  src/colour/colour.cpp
  src/material/material.cpp
  src/material/flat_shader.cpp
  src/material/lambert_shader.cpp
  src/light/light.cpp
  src/image/image.cpp
  src/camera/camera.cpp
  src/render/trace.cpp
  src/io/png_saver.cpp
  src/io/jpeg_saver.cpp
)
target_include_directories(raytracer PRIVATE src)
target_link_libraries(raytracer PRIVATE lodepng stb_image_write)

# Testing
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.7.1
)
FetchContent_MakeAvailable(Catch2)

enable_testing()

add_executable(tests
  tests/test_main.cpp
  tests/test_helpers.cpp
  tests/math/test_vector.cpp
  tests/ray/test_ray.cpp
  tests/colour/test_colour.cpp
  tests/geometry/test_plane.cpp
  tests/geometry/test_sphere.cpp
  tests/geometry/test_triangle.cpp
  tests/material/test_material.cpp
  tests/material/test_flat_shader.cpp
  tests/material/test_lambert_shader.cpp
  tests/light/test_light.cpp
  tests/scene/test_scene.cpp
  tests/render/test_trace.cpp
  tests/camera/test_camera.cpp
  tests/image/test_image.cpp
  tests/io/test_png_saver.cpp
  tests/io/test_jpeg_saver.cpp
  src/math/vector.cpp
  src/ray/ray.cpp
  src/geometry/plane.cpp
  src/geometry/sphere.cpp
  src/geometry/triangle.cpp
  src/scene/scene.cpp
  src/colour/colour.cpp
  src/material/material.cpp
  src/material/flat_shader.cpp
  src/material/lambert_shader.cpp
  src/light/light.cpp
  src/image/image.cpp
  src/camera/camera.cpp
  src/render/trace.cpp
  src/io/png_saver.cpp
  src/io/jpeg_saver.cpp
)
target_include_directories(tests PRIVATE src tests)
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain lodepng stb_image_write)

include(CTest)
include(Catch)
catch_discover_tests(tests)
