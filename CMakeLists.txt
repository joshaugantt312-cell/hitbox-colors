cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(HitboxColors VERSION 1.1.0)

# Mega Hack extensions wrapper (adds our tab to Mega Hack's menu), pinned to one commit.
include(FetchContent)
FetchContent_Declare(mhext
    GIT_REPOSITORY https://github.com/slgman/Mega-Hack-Extensions.git
    GIT_TAG d8c0ac4fe6aa481beaafa68eca36acd352fcc426
    SOURCE_SUBDIR no-cmake-here
)
FetchContent_MakeAvailable(mhext)
# The wrapper targets Geode 5; Mod::getBinaryPath() is gone in Geode 6, so find MH's dll by name.
file(READ ${mhext_SOURCE_DIR}/src/mh/api.cpp MH_API)
string(REPLACE "mod->getBinaryPath().filename().wstring().c_str()" "L\"absolllute.megahack.dll\"" MH_API "${MH_API}")
file(WRITE ${mhext_SOURCE_DIR}/src/mh/api.cpp "${MH_API}")
file(GLOB MH_SOURCES ${mhext_SOURCE_DIR}/src/mh/*.cpp)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
    src/mhtab.cpp
    ${MH_SOURCES}
)
target_include_directories(${PROJECT_NAME} PRIVATE src ${mhext_SOURCE_DIR}/src)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})
