# CMake reads this file and works out how to build the project.
# Day to day it should not need editing:
#   - new .cpp and .h files anywhere in Source/ are picked up on their own
#   - new .slang files directly in Shaders/ are compiled on their own
# It only needs a change when a new library is added.


# --- Project basics ---

# The oldest CMake version that is allowed to build this. Newer is fine.
cmake_minimum_required(VERSION 3.24)

# The project's name and language. CXX is CMake's name for C++.
project(Yggdrasill LANGUAGES CXX)

# Use C++20.
set(CMAKE_CXX_STANDARD 20)

# Stop with an error if the compiler can't do C++20, instead of quietly using an older version.
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# --- Tools from the Vulkan SDK ---

# Find the Vulkan headers and library. Stop if the SDK isn't installed.
find_package(Vulkan REQUIRED)

# Find slangc, the program that turns .slang files into .spv files the GPU driver can read.
find_program(SLANGC slangc HINTS "$ENV{VULKAN_SDK}/Bin" REQUIRED)


# --- Libraries downloaded from GitHub ---

# Load CMake's built-in downloader. Each library is only downloaded the first time.
include(FetchContent)

# GLFW opens the window and reads the keyboard and mouse. GIT_TAG is the exact version to use.
FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4)

# Dear ImGui draws the debug menus. Same version as Caelus.
FetchContent_Declare(imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG v1.92.9b-docking)

# Download both and make them usable below.
FetchContent_MakeAvailable(glfw imgui)

# ImGui has no CMake file of its own, so list the files it needs and build them as a small library.
add_library(imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_vulkan.cpp)

# Let code that uses ImGui write #include "imgui.h" without a long path.
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)

# ImGui itself needs GLFW and Vulkan.
target_link_libraries(imgui PUBLIC glfw Vulkan::Vulkan)


# --- The engine ---

# Collect every .cpp and .h file in Source/. CONFIGURE_DEPENDS means "look again on every build".
file(GLOB_RECURSE YGGDRASILL_SOURCES CONFIGURE_DEPENDS
        ${CMAKE_SOURCE_DIR}/Source/*.cpp
        ${CMAKE_SOURCE_DIR}/Source/*.h)

# Build those files into Yggdrasill.exe.
add_executable(Yggdrasill ${YGGDRASILL_SOURCES})

# Includes start from Source/, for example #include "Renderer/Renderer.h".
target_include_directories(Yggdrasill PRIVATE ${CMAKE_SOURCE_DIR}/Source)

# Connect the libraries to the engine.
target_link_libraries(Yggdrasill PRIVATE glfw Vulkan::Vulkan imgui)


# --- Shaders ---

# The folder the compiled shaders end up in.
set(SHADER_OUTPUT_DIR ${CMAKE_BINARY_DIR}/Shaders)

# Create that folder.
file(MAKE_DIRECTORY ${SHADER_OUTPUT_DIR})

# Give the C++ code that folder as text, so it can find the shaders no matter where the .exe is started from.
# In C++: YGGDRASILL_SHADER_DIR "/Triangle.spv"
target_compile_definitions(Yggdrasill PRIVATE YGGDRASILL_SHADER_DIR="${SHADER_OUTPUT_DIR}")

# Collect the .slang files directly in Shaders/. Files in subfolders are skipped on purpose:
# code shared between shaders goes there, and gets compiled as part of whichever shader imports it.
file(GLOB YGGDRASILL_SHADERS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/Shaders/*.slang)

# Collect the shared .slang files in those subfolders, so a change to one of them recompiles the shaders.
file(GLOB_RECURSE YGGDRASILL_SHARED_SHADERS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/Shaders/*/*.slang)

# Do the following once for each shader file.
foreach(SHADER ${YGGDRASILL_SHADERS})
    # Get the name without folder or extension: Shaders/Triangle.slang becomes Triangle.
    get_filename_component(SHADER_NAME ${SHADER} NAME_WE)

    # Where this shader's compiled version goes.
    set(SHADER_OUTPUT ${SHADER_OUTPUT_DIR}/${SHADER_NAME}.spv)

    # How to compile it. The options, in order:
    #   -target spirv                 make SPIR-V, the format Vulkan takes
    #   -fvk-use-entrypoint-name      keep your own function names instead of renaming them to "main"
    #   -matrix-layout-column-major   read matrices in the same memory order as GLSL, like in Caelus
    #   -I                            where to look for imported files
    #   -o                            where to write the result
    # DEPENDS recompiles it when the shader itself or any shared file changes.
    # COMMENT is the text shown while building, and VERBATIM handles spaces in paths correctly.
    add_custom_command(
            OUTPUT ${SHADER_OUTPUT}
            COMMAND ${SLANGC} ${SHADER}
                    -target spirv
                    -fvk-use-entrypoint-name
                    -matrix-layout-column-major
                    -I ${CMAKE_SOURCE_DIR}/Shaders
                    -o ${SHADER_OUTPUT}
            DEPENDS ${SHADER} ${YGGDRASILL_SHARED_SHADERS}
            COMMENT "Compiling ${SHADER_NAME}.slang"
            VERBATIM)

    # Make the engine depend on the compiled shader, so building the engine also builds its shaders.
    target_sources(Yggdrasill PRIVATE ${SHADER_OUTPUT})
endforeach()
