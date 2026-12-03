cmake_minimum_required(VERSION 3.22)

set(CMAKE_CXX_STANDARD 17)

# ON to ship a game
set(PRODUCTION_BUILD OFF CACHE BOOL "Make this a production build" FORCE)

# ensure Raylib is build as static lib
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries" FORCE)

project(terraria-cpp-course)

add_subdirectory(thirdparty/raylib-6.2)
add_subdirectory(thirdparty/imgui-1.89.7-docking)
add_subdirectory(thirdparty/rlimgui)

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable("${CMAKE_PROJECT_NAME}"
        src/gameLayer/asset_manager.cpp
        src/gameLayer/asset_manager.h
        src/gameLayer/blocks.h
        src/gameLayer/game_map.cpp
        src/gameLayer/game_map.h
        src/gameLayer/helpers.cpp
        src/gameLayer/helpers.h
        src/gameLayer/walls.h)

set_property(TARGET "${CMAKE_PROJECT_NAME}" PROPERTY CXX_STANDARD 17)

if(PRODUCTION_BUILD)
    target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="./resources/")
    target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC PRODUCTION_BUILD=1)
else()
    target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/")
    target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC PRODUCTION_BUILD=0)
endif()

target_sources("${CMAKE_PROJECT_NAME}" PRIVATE ${MY_SOURCES})

target_include_directories("${CMAKE_PROJECT_NAME}" PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer")
target_include_directories("${CMAKE_PROJECT_NAME}" PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/platform")


target_link_libraries("${CMAKE_PROJECT_NAME}" PRIVATE raylib_static imgui rlimgui)
