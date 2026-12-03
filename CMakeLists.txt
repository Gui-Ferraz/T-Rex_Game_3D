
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
    src/graphics/NormalGenerator.cpp
)

# Game Lib
add_library(game
    src/game/Player.cpp
    src/game/Obstacle.cpp
    src/game/ObstacleManager.cpp
    src/game/Collision.cpp
    src/game/Sun.cpp
)

target_include_directories(math PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(graphics PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(game PUBLIC ${CMAKE_SOURCE_DIR}/include)

# Main executable
add_executable(TRex3D src/main.cpp)

target_link_libraries(TRex3D PRIVATE
    math
    graphics
    game
    SFML::Graphics
    SFML::Window
    SFML::System
)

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