cmake_minimum_required(VERSION 3.22...3.31)
project(CubeArchitect LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build configuration" FORCE)
endif()

include(FetchContent)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static libraries" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "Skip raylib examples" FORCE)
set(USE_EXTERNAL_GLFW OFF CACHE STRING "Use raylib's bundled GLFW" FORCE)
FetchContent_Declare(raylib
    URL https://codeload.github.com/raysan5/raylib/tar.gz/refs/tags/6.2
    URL_HASH SHA256=df7a13129b1bec9e73a6962efff170beba310ee6eab8f94cd000b7316b4db5ee
)
FetchContent_MakeAvailable(raylib)

set(font_data "${CMAKE_CURRENT_BINARY_DIR}/crumbline.h")
add_custom_command(
    OUTPUT "${font_data}"
    COMMAND "${CMAKE_COMMAND}" "-DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts/Crumbline-Regular.ttf"
            "-DOUTPUT=${font_data}" -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedFont.cmake"
    DEPENDS assets/fonts/Crumbline-Regular.ttf cmake/EmbedFont.cmake
    VERBATIM
)

add_library(ui STATIC src/grid.c src/ui.c src/cmath.c)
target_include_directories(ui PUBLIC src)
target_link_libraries(ui PUBLIC raylib)
if(UNIX AND NOT APPLE AND NOT EMSCRIPTEN)
    target_link_libraries(ui PUBLIC m)
endif()
target_compile_features(ui PUBLIC c_std_11)

add_executable(cube-architect src/main.c "${font_data}")
target_include_directories(cube-architect PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(cube-architect PRIVATE ui)
if(EMSCRIPTEN)
    # Extend raylib's existing runtime exports without passing conflicting flags.
    get_target_property(web_options raylib INTERFACE_LINK_OPTIONS)
    list(TRANSFORM web_options REPLACE "EXPORTED_RUNTIME_METHODS=ccall$"
         "EXPORTED_RUNTIME_METHODS=ccall,requestFullscreen")
    set_property(TARGET raylib PROPERTY INTERFACE_LINK_OPTIONS "${web_options}")
    set(shell "${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html")
    set_target_properties(cube-architect PROPERTIES OUTPUT_NAME index SUFFIX ".html" LINK_DEPENDS "${shell}")
    target_link_options(cube-architect PRIVATE --shell-file "${shell}" -sALLOW_MEMORY_GROWTH=1)
endif()
