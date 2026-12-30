cmake_minimum_required(VERSION 3.20)
project(mtasa-race LANGUAGES C CXX RC)

# The game is a 32-bit program, and the code relies on x86 inline assembly.
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "MTA:SA Race needs the 32-bit (x86) Visual C++ compiler; run 'cmake --preset release' from an x86 developer prompt.")
endif()

set(MTA_DIST_DIR "${CMAKE_BINARY_DIR}/dist" CACHE PATH "Directory the packaged build is written to")

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(cmake/targets.cmake)

# Data files of a packaged build.
add_custom_target(mta-data ALL
    COMMAND "${CMAKE_COMMAND}" "-DMTA_PACKAGE_DIR=${PROJECT_SOURCE_DIR}/package" "-DMTA_DIST_DIR=${MTA_DIST_DIR}"
        -P "${PROJECT_SOURCE_DIR}/cmake/copy-package.cmake"
    COMMENT "Copying package data files to ${MTA_DIST_DIR}"
    VERBATIM)
