cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(HitboxColors VERSION 1.1.1)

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
# Mega Hack 9.3: registerTab takes bytes, define returns by value, safe_mode moved.
string(REPLACE "#include \"api.hpp\"" "#include \"api.hpp\"\n#include \"hc_compat.hpp\"" MH_API "${MH_API}")
string(REPLACE "?registerTab@extensions@hackpro@@YA_NAEAV?$basic_istream@DU?$char_traits@D@std@@@std@@PEAVDelegate@12@@Z" "?registerTab@extensions@hackpro@@YA_NV?$span@$$CBE$0?0@std@@PEAVDelegate@12@@Z" MH_API "${MH_API}")
string(REPLACE "using Fn_define      = std::string const&(*)" "using Fn_define      = std::string(*)" MH_API "${MH_API}")
string(REPLACE "?define@hackpro@@YAAEBV?$basic_string" "?define@hackpro@@YA?AV?$basic_string" MH_API "${MH_API}")
string(REPLACE "safe_mode@utils@mega" "cheat_status@hacks@mega" MH_API "${MH_API}")
string(REPLACE "return detail::p_registerTab ? detail::p_registerTab(stream, delegate) : false;" "std::string s((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>()); return registerTab(s, delegate);" MH_API "${MH_API}")
string(REPLACE "std::istringstream ss(json);" "return hc_registerTabBytes(reinterpret_cast<void*>(detail::p_registerTab), json, delegate);" MH_API "${MH_API}")
string(REPLACE "return registerTab(ss, delegate);" "" MH_API "${MH_API}")
file(WRITE ${mhext_SOURCE_DIR}/src/mh/api.cpp "${MH_API}")
file(GLOB MH_SOURCES ${mhext_SOURCE_DIR}/src/mh/*.cpp)

# nlohmann/json (header only), used to try binary formats for the Mega Hack tab.
FetchContent_Declare(nljson
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
    SOURCE_SUBDIR no-cmake-here
)
FetchContent_MakeAvailable(nljson)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
    src/mhtab.cpp
    src/hc_compat.cpp
    ${MH_SOURCES}
)
target_include_directories(${PROJECT_NAME} PRIVATE src ${mhext_SOURCE_DIR}/src ${nljson_SOURCE_DIR}/single_include)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})
