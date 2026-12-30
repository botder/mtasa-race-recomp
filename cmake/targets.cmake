# Target definitions. Read by both sub-builds; each defines the targets of its own toolset.

set(SRC "${PROJECT_SOURCE_DIR}/src")
set(TP "${PROJECT_SOURCE_DIR}/third_party")

# Every flag is spelled out per target below; drop CMake's defaults (/GR, /Zi, runtime selection, ...).
string(REGEX MATCH "/X" _mta_x "${CMAKE_CXX_FLAGS}")
foreach(lang C CXX)
    set(CMAKE_${lang}_FLAGS "${_mta_x} /nologo")
    set(CMAKE_${lang}_FLAGS_RELEASE "")
    set(CMAKE_${lang}_STANDARD_LIBRARIES "")
endforeach()
set(CMAKE_MSVC_RUNTIME_LIBRARY "")
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "")
foreach(kind EXE SHARED MODULE)
    set(CMAKE_${kind}_LINKER_FLAGS_RELEASE "/INCREMENTAL:NO /OPT:REF /OPT:ICF /DEBUG")
endforeach()

link_directories("${MTA_LIB_DIR}")
# Only used by the SP1 toolset; declared here because both sub-builds receive it.

set(MTA_SYSTEM_LIBS kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)

# mta_compile(<target> [RUNTIME /MT|/MD|/ML] [NO_GS])
function(mta_compile target)
    cmake_parse_arguments(ARG "NO_GS" "RUNTIME" "" ${ARGN})
    if(NOT ARG_RUNTIME)
        set(ARG_RUNTIME /MT)
    endif()
    target_compile_options(${target} PRIVATE /O2 ${ARG_RUNTIME} /EHsc /W3)
    if(NOT ARG_NO_GS)
        target_compile_options(${target} PRIVATE /GS)
    endif()
    target_compile_definitions(${target} PRIVATE WIN32)
endfunction()

# mta_output(<target> <directory below the packaged build> <file name without extension>)
function(mta_output target directory name)
    set_target_properties(${target} PROPERTIES
        OUTPUT_NAME "${name}"
        PREFIX ""
        RUNTIME_OUTPUT_DIRECTORY "${MTA_DIST_DIR}/${directory}"
        ARCHIVE_OUTPUT_DIRECTORY "${MTA_LIB_DIR}"
        PDB_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/pdb/${target}")
    # Import libraries of targets sharing a file name (Client.dll, net.dll) must not overwrite each other.
    if(name STREQUAL "Client" OR name STREQUAL "net")
        set_target_properties(${target} PROPERTIES ARCHIVE_OUTPUT_NAME "${target}")
    endif()
endfunction()

function(mta_sources var)
    set(patterns "")
    foreach(pattern IN LISTS ARGN)
        list(APPEND patterns "${SRC}/${pattern}")
    endforeach()
    file(GLOB files CONFIGURE_DEPENDS ${patterns})
    set(${var} ${files} PARENT_SCOPE)
endfunction()

include("${CMAKE_CURRENT_LIST_DIR}/targets-${MTA_TOOLSET}.cmake")
