cmake_minimum_required(VERSION 3.16)

project(VenusMail VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)   # No compiler-specific extensions

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build/bin)

file(GLOB_RECURSE SOURCES "src/*.cpp")

# Print which source files were found (helpful for debugging)
message(STATUS "Found source files:")
foreach(src ${SOURCES})
    message(STATUS "  ${src}")
endforeach()

# Create an executable called "VenusMail" from all found sources
add_executable(VenusMail ${SOURCES})

# ── Include directories
# Tell the compiler where to find .h header files.
# PRIVATE = only this target needs these include paths.
# Without this, #include "App.h" would fail.
target_include_directories(VenusMail PRIVATE
    src              # Our own headers
    src/models
    src/views
    src/controllers
    src/services
    src/database
    src/utils
)

target_compile_options(VenusMail PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

# Status messages 
message(STATUS "")
message(STATUS "VenusMail ${PROJECT_VERSION} ready to build")
message(STATUS "  C++ Standard : C++${CMAKE_CXX_STANDARD}")
message(STATUS "  Build type   : ${CMAKE_BUILD_TYPE}")
message(STATUS "  Output dir   : ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "")