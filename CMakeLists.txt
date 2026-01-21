cmake_minimum_required(VERSION 3.10)
project(MyPhysicsEngine)
set(CMAKE_CXX_STANDARD 17)

# Include the headers
include_directories(${CMAKE_SOURCE_DIR}/Dependencies/GLFW/include)

# Create executable with BOTH files
# We add glad.c here because it needs to be compiled!
add_executable(PhysicsEngine main.cpp glad.c)

# Link Libraries (Removed GLEW, kept the rest)
target_link_libraries(PhysicsEngine 
    ${CMAKE_SOURCE_DIR}/Dependencies/GLFW/lib/libglfw3.a
    GL
    m
    X11
    pthread
    Xrandr
    Xi
    dl
)
