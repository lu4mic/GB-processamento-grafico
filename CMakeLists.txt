cmake_minimum_required(VERSION 3.16)

project(GB_TILEMAP_ISOMETRICO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(PkgConfig REQUIRED)
find_package(glfw3 QUIET)
find_package(glm QUIET)

add_executable(gb_tilemap_isometrico
    src/main.cpp
    src/Game.cpp
    src/TileMap.cpp
    src/Player.cpp
    src/Renderer.cpp
    src/Shader.cpp
    src/Texture.cpp
    src/GLApi.cpp
)

target_include_directories(gb_tilemap_isometrico PRIVATE src)
target_compile_definitions(gb_tilemap_isometrico PRIVATE
    GB_TILEMAP_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

if (glfw3_FOUND)
    target_link_libraries(gb_tilemap_isometrico PRIVATE glfw OpenGL::GL)
else()
    pkg_check_modules(GLFW REQUIRED glfw3)
    target_include_directories(gb_tilemap_isometrico PRIVATE ${GLFW_INCLUDE_DIRS})
    target_link_directories(gb_tilemap_isometrico PRIVATE ${GLFW_LIBRARY_DIRS})
    target_link_libraries(gb_tilemap_isometrico PRIVATE ${GLFW_LIBRARIES} OpenGL::GL)
endif()

if (glm_FOUND)
    target_link_libraries(gb_tilemap_isometrico PRIVATE glm::glm)
else()
    pkg_check_modules(GLM REQUIRED glm)
    target_include_directories(gb_tilemap_isometrico PRIVATE ${GLM_INCLUDE_DIRS})
endif()
