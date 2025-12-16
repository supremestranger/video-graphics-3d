cmake_minimum_required(VERSION 3.20)
project(gfx)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add GLFW from source directory
add_subdirectory(external/glfw)

# Create executable with our source and glad source
add_executable(${PROJECT_NAME}
    gfx.cpp
    external/glad/src/glad.c
 "mesh.hpp")

# Set include directories for the target
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/external/glad/include
    ${CMAKE_SOURCE_DIR}/external/glm
    ${CMAKE_SOURCE_DIR}/external/glfw/include
    ${CMAKE_SOURCE_DIR}/external/tinyobjloader
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    opengl32
)
