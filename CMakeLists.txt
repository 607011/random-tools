cmake_minimum_required(VERSION 3.16)
project(randomtools LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(BZip2 REQUIRED)
find_package(Boost QUIET)

# Migrated to CMake so far; the rest of the tree (gen/, rng/, randcam/, ...)
# has no build system yet and will be moved over module by module.
add_subdirectory(test)
add_subdirectory(rng-assessor)

# rng-analyzer links against TestU01, which the submodule builds itself via
# its own autotools setup (see README) rather than through this CMake
# project. Only wire it up once that one-time build has actually happened.
find_path(TESTU01_INCLUDE_DIR unif01.h PATHS ${CMAKE_SOURCE_DIR}/TestU01/include)

# TestU01's own libtool build produces both static (.a) and shared (.dylib/.so)
# libraries; the shared ones carry a hardcoded /usr/local/lib install name that
# was never actually installed there, so force the static archives here.
set(_saved_find_library_suffixes ${CMAKE_FIND_LIBRARY_SUFFIXES})
set(CMAKE_FIND_LIBRARY_SUFFIXES .a)
find_library(TESTU01_TESTU01_LIB testu01 PATHS ${CMAKE_SOURCE_DIR}/TestU01/testu01/.libs)
find_library(TESTU01_PROBDIST_LIB probdist PATHS ${CMAKE_SOURCE_DIR}/TestU01/probdist/.libs)
find_library(TESTU01_MYLIB_LIB mylib PATHS ${CMAKE_SOURCE_DIR}/TestU01/mylib/.libs)
set(CMAKE_FIND_LIBRARY_SUFFIXES ${_saved_find_library_suffixes})

if(TESTU01_INCLUDE_DIR AND TESTU01_TESTU01_LIB AND TESTU01_PROBDIST_LIB AND TESTU01_MYLIB_LIB)
    add_subdirectory(rng-analyzer)
else()
    message(STATUS "TestU01 submodule nicht gebaut (siehe README) - rng-analyzer wird nicht gebaut")
endif()
