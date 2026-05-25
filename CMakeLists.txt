cmake_minimum_required(VERSION 3.16)
project(VenusMail VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Where to put the compiled .exe
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build/bin)

# GLFW — the window creation library

set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(libs/glfw)

# Dear ImGui — the UI rendering library

set(IMGUI_DIR libs/imgui)

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

# OpenGL — the graphics rendering API

find_package(OpenGL REQUIRED)

# Source files — everything in src/
file(GLOB_RECURSE VENUSMAIL_SOURCES "src/*.cpp")

# Print discovered source files (helpful for debugging)
message(STATUS "VenusMail source files:")
foreach(src ${VENUSMAIL_SOURCES})
    message(STATUS "  ${src}")
endforeach()

# Create the executable

add_executable(VenusMail
    ${VENUSMAIL_SOURCES}
    ${IMGUI_SOURCES}
)

# Include directories

target_include_directories(VenusMail PRIVATE
    src
    src/models
    src/views
    src/controllers
    src/services
    src/database
    src/utils
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    libs/glfw/include
)

# Link libraries

target_link_libraries(VenusMail PRIVATE
    glfw
    OpenGL::GL
)


# Compiler warnings

target_compile_options(VenusMail PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

message(STATUS "")
message(STATUS "VenusMail ${PROJECT_VERSION} configured")
message(STATUS "  ImGui   : ${IMGUI_DIR}")
message(STATUS "  GLFW    : libs/glfw")
message(STATUS "  OpenGL  : ${OPENGL_gl_LIBRARY}")
message(STATUS "")