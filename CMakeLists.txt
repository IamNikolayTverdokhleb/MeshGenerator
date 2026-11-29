cmake_minimum_required(VERSION 3.16)

project(MeshGenerator
        VERSION 0.1.0
        DESCRIPTION "1D finite-element solver with a simple mesh generator"
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---- Eigen -----------------------------------------------------------------
# Use an installed Eigen (e.g. `brew install eigen`, `apt install libeigen3-dev`).
# If none is found, it can be downloaded automatically.
option(MESHGEN_FETCH_EIGEN "Download Eigen if it is not installed" ON)

find_package(Eigen3 3.3 QUIET NO_MODULE)

if(NOT Eigen3_FOUND)
    if(MESHGEN_FETCH_EIGEN)
        include(FetchContent)
        if(EXISTS "${FETCHCONTENT_BASE_DIR}/eigen-src/Eigen/Dense")
            message(STATUS "Eigen3 not installed - using copy in ${FETCHCONTENT_BASE_DIR}")
        else()
            message(STATUS "Eigen3 not installed - downloading it (one time)")
        endif()
        if(POLICY CMP0169)
            cmake_policy(SET CMP0169 OLD)  # allow FetchContent_Populate (header-only use)
        endif()
        FetchContent_Declare(eigen
            URL https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.tar.gz
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
        FetchContent_GetProperties(eigen)
        if(NOT eigen_POPULATED)
            FetchContent_Populate(eigen)  # header-only: no need to build Eigen itself
        endif()
        add_library(Eigen3::Eigen INTERFACE IMPORTED)
        target_include_directories(Eigen3::Eigen INTERFACE "${eigen_SOURCE_DIR}")
    else()
        message(FATAL_ERROR
            "Eigen3 not found. Install it, pass -DEigen3_DIR=<path>, "
            "or configure with -DMESHGEN_FETCH_EIGEN=ON.")
    endif()
endif()

# ---- Core library ----------------------------------------------------------
add_library(meshgen_core STATIC
    src/meshGenerator.cpp
    src/solverObject.cpp
)
target_include_directories(meshgen_core PUBLIC src)
target_link_libraries(meshgen_core PUBLIC Eigen3::Eigen)

if(MSVC)
    target_compile_options(meshgen_core PUBLIC /W4)
else()
    target_compile_options(meshgen_core PUBLIC -Wall -Wextra)
endif()

# ---- Test programs ---------------------------------------------------------
add_executable(test_meshgenerator test/test_meshgenerator.cpp)
target_link_libraries(test_meshgenerator PRIVATE meshgen_core)

add_executable(test_solver test/test_solver.cpp)
target_link_libraries(test_solver PRIVATE meshgen_core)
