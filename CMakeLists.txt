
cmake_minimum_required(VERSION 3.16)

project(TRex3D LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SFML
set(SFML_DIR "${CMAKE_SOURCE_DIR}/external/SFML/lib/cmake/SFML")
find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

# Math Lib
add_library(math
    src/math/Vector2.cpp
    src/math/Vector3.cpp
    src/math/Vector4.cpp
    src/math/Matrix4.cpp
)

target_include_directories(math PUBLIC include)

# Graphics Lib
add_library(graphics
    src/graphics/Framebuffer.cpp
    src/graphics/ZBuffer.cpp
    src/graphics/Transform.cpp
    src/graphics/Camera.cpp
    src/graphics/Viewport.cpp
    src/graphics/Rasterizer.cpp
    src/graphics/Material.cpp
    src/graphics/Light.cpp
    src/graphics/Lighting.cpp
    src/graphics/Scene.cpp
    src/graphics/Renderer.cpp
    src/graphics/MeshFactory.cpp
    src/game/Player.cpp
    src/game/Obstacle.cpp
    src/game/ObstacleManager.cpp
    src/game/Collision.cpp
    src/game/Sun.cpp
    src/graphics/NormalGenerator.cpp
)

target_include_directories(graphics PUBLIC include)

# Tests
add_executable(math_tests tests/math_tests.cpp)
add_executable(graphics_tests tests/graphics_tests.cpp)
add_executable(mesh_tests tests/mesh_tests.cpp)
add_executable(transform_tests tests/transform_tests.cpp)
add_executable(camera_tests tests/camera_tests.cpp)
add_executable(viewport_tests tests/viewport_tests.cpp)
add_executable(rasterizer_tests tests/rasterizer_tests.cpp)
add_executable(material_tests tests/material_tests.cpp)
add_executable(light_tests tests/light_tests.cpp)
add_executable(lighting_tests tests/lighting_tests.cpp)
add_executable(renderer_tests tests/renderer_tests.cpp)
add_executable(mesh_factory_tests tests/mesh_factory_tests.cpp)
add_executable(normal_generator_tests tests/normal_generator_tests.cpp)

add_executable(TRex3D src/main.cpp)

target_link_libraries(math_tests PRIVATE math)
target_link_libraries(graphics_tests PRIVATE graphics math)
target_link_libraries(mesh_tests PRIVATE graphics math)
target_link_libraries(transform_tests PRIVATE graphics math)
target_link_libraries(camera_tests PRIVATE graphics math)
target_link_libraries(viewport_tests PRIVATE graphics math)
target_link_libraries(rasterizer_tests PRIVATE graphics math)
target_link_libraries(material_tests PRIVATE graphics math)
target_link_libraries(light_tests PRIVATE graphics math)
target_link_libraries(lighting_tests PRIVATE graphics math)
target_link_libraries(renderer_tests PRIVATE graphics math)
target_link_libraries(mesh_factory_tests PRIVATE graphics math)
target_link_libraries(normal_generator_tests PRIVATE graphics math)

target_link_libraries(TRex3D PRIVATE
    graphics
    math
    SFML::Graphics
    SFML::Window
    SFML::System
)

# Compiler
if(MSVC)
    target_compile_options(math PRIVATE /W4)
    target_compile_options(math_tests PRIVATE /W4)
else()
    target_compile_options(math PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(math_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

# SFML DLLs
if(WIN32)
    add_custom_command(TARGET TRex3D POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SFML::Graphics>
        $<TARGET_FILE:SFML::Window>
        $<TARGET_FILE:SFML::System>
        $<TARGET_FILE_DIR:TRex3D>
    )
endif()

enable_testing()

add_test(NAME math_tests COMMAND math_tests)
add_test(NAME graphics_tests COMMAND graphics_tests)
add_test(NAME mesh_tests COMMAND mesh_tests)
add_test(NAME transform_tests COMMAND transform_tests)
add_test(NAME camera_tests COMMAND camera_tests)
add_test(NAME viewport_tests COMMAND viewport_tests)
add_test(NAME rasterizer_tests COMMAND rasterizer_tests)
add_test(NAME material_tests COMMAND material_tests)
add_test(NAME light_tests COMMAND light_tests)
add_test(NAME lighting_tests COMMAND lighting_tests)
add_test(NAME renderer_tests COMMAND renderer_tests)
add_test(NAME mesh_factory_tests COMMAND mesh_factory_tests)
add_test(NAME normal_generator_tests COMMAND normal_generator_tests)