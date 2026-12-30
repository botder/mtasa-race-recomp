# Common part of the Visual C++ 7.1 toolchain files. The including file sets
# MTA_TC_BIN, MTA_TC_INCLUDE_DIRS and MTA_TC_LIB_DIRS.

set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

foreach(tool cl.exe link.exe lib.exe rc.exe)
    if(NOT EXISTS "${MTA_TC_BIN}/${tool}")
        message(FATAL_ERROR "Toolchain is incomplete: ${MTA_TC_BIN}/${tool} not found")
    endif()
endforeach()

set(CMAKE_C_COMPILER "${MTA_TC_BIN}/cl.exe")
set(CMAKE_CXX_COMPILER "${MTA_TC_BIN}/cl.exe")
set(CMAKE_RC_COMPILER "${MTA_TC_BIN}/rc.exe")
set(CMAKE_LINKER "${MTA_TC_BIN}/link.exe")
set(CMAKE_AR "${MTA_TC_BIN}/lib.exe")

# Passed as options rather than through INCLUDE/LIB, so that a build does not depend on the
# environment it is started from. /X also hides the INCLUDE of any other installed compiler.
set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES ${MTA_TC_INCLUDE_DIRS})
set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES ${MTA_TC_INCLUDE_DIRS})
set(CMAKE_RC_STANDARD_INCLUDE_DIRECTORIES ${MTA_TC_INCLUDE_DIRS})
set(CMAKE_C_FLAGS_INIT "/X")
set(CMAKE_CXX_FLAGS_INIT "/X")

set(_mta_link_flags "")
foreach(dir IN LISTS MTA_TC_LIB_DIRS)
    string(APPEND _mta_link_flags " /LIBPATH:\"${dir}\"")
endforeach()
set(CMAKE_EXE_LINKER_FLAGS_INIT "${_mta_link_flags}")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "${_mta_link_flags}")
set(CMAKE_MODULE_LINKER_FLAGS_INIT "${_mta_link_flags}")
