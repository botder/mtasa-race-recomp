cmake_minimum_required(VERSION 3.20)

# The targets need two different compilers (VS 2003 and VS 2003 SP1) and CMake allows one per build
# tree. A top-level configure therefore only drives two sub-builds of this same file, one per
# toolchain. MTA_TOOLSET is set in those.
if(DEFINED MTA_TOOLSET)
    project(mtasa-race LANGUAGES C CXX RC)
    include(cmake/targets.cmake)
    return()
endif()

project(mtasa-race LANGUAGES NONE)
include(ExternalProject)

set(MTA_DIST_DIR "${CMAKE_BINARY_DIR}/dist" CACHE PATH "Directory the packaged build is written to")
set(MTA_LIB_DIR "${CMAKE_BINARY_DIR}/lib")

function(mta_add_toolset toolset)
    cmake_parse_arguments(ARG "" "" "DEPENDS" ${ARGN})
    ExternalProject_Add(${toolset}
        SOURCE_DIR "${CMAKE_SOURCE_DIR}"
        BINARY_DIR "${CMAKE_BINARY_DIR}/${toolset}"
        CMAKE_ARGS
            "-DCMAKE_TOOLCHAIN_FILE=${CMAKE_SOURCE_DIR}/cmake/toolchains/${toolset}.cmake"
            "-DCMAKE_BUILD_TYPE=Release"
            "-DMTA_TOOLSET=${toolset}"
            "-DMTA_DIST_DIR=${MTA_DIST_DIR}"
            "-DMTA_LIB_DIR=${MTA_LIB_DIR}"
        INSTALL_COMMAND ""
        BUILD_ALWAYS ON
        USES_TERMINAL_CONFIGURE ON
        USES_TERMINAL_BUILD ON
        DEPENDS ${ARG_DEPENDS})
endfunction()

mta_add_toolset(vs2003)
# core.dll (SP1) links against libraries built by the vs2003 toolset.
mta_add_toolset(vs2003-sp1 DEPENDS vs2003)

# Data files of a packaged build, plus the runtime DLL the server needs beside its executable.
add_custom_target(mta-data ALL
    COMMAND "${CMAKE_COMMAND}" "-DMTA_PACKAGE_DIR=${CMAKE_SOURCE_DIR}/package" "-DMTA_DIST_DIR=${MTA_DIST_DIR}"
        -P "${CMAKE_SOURCE_DIR}/cmake/copy-package.cmake"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_SOURCE_DIR}/package/MTA/xerces-c_2_7.dll" "${MTA_DIST_DIR}/server/xerces-c_2_7.dll"
    COMMENT "Copying package data files to ${MTA_DIST_DIR}"
    VERBATIM)
add_dependencies(mta-data vs2003 vs2003-sp1)
