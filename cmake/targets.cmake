set(SRC "${PROJECT_SOURCE_DIR}/src")
set(TP "${PROJECT_SOURCE_DIR}/third_party")

# NDEBUG is set per target below: several modules are meant to keep their assertions.
string(REPLACE "/DNDEBUG" "" CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}")
string(REPLACE "/DNDEBUG" "" CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE}")

# No redistributable needed for our own modules.
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)

# Defined empty, so that the sources' own "#define WIN32_LEAN_AND_MEAN" does not clash.
add_compile_definitions(WIN32_LEAN_AND_MEAN= NOMINMAX=)

set(MTA_SYSTEM_LIBS kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)

# mta_output(<target> <directory below the packaged build> <file name without extension>)
function(mta_output target directory name)
    set_target_properties(${target} PROPERTIES
        OUTPUT_NAME "${name}"
        PREFIX ""
        RUNTIME_OUTPUT_DIRECTORY "${MTA_DIST_DIR}/${directory}"
        LIBRARY_OUTPUT_DIRECTORY "${MTA_DIST_DIR}/${directory}"    # MODULE libraries
        ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib"
        PDB_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/pdb/${target}")
    # Import libraries of targets sharing a file name (Client.dll, net.dll) must not overwrite each other.
    if(name STREQUAL "Client" OR name STREQUAL "net")
        set_target_properties(${target} PROPERTIES ARCHIVE_OUTPUT_NAME "${target}")
    endif()
    target_compile_definitions(${target} PRIVATE WIN32)
    target_link_options(${target} PRIVATE /DEBUG /OPT:REF /OPT:ICF /INCREMENTAL:NO /SAFESEH:NO)
endfunction()

function(mta_sources var)
    set(patterns "")
    foreach(pattern IN LISTS ARGN)
        list(APPEND patterns "${SRC}/${pattern}")
    endforeach()
    file(GLOB files CONFIGURE_DEPENDS ${patterns})
    set(${var} ${files} PARENT_SCOPE)
endfunction()

# Precompiles StdInc.h once for the target. Sources that don't include it are compiled without it.
function(mta_precompiled_header target header)
    target_precompile_headers(${target} PRIVATE "${SRC}/${header}")
    get_target_property(sources ${target} SOURCES)
    foreach(source IN LISTS sources)
        if(source MATCHES "\\.cpp$")
            file(STRINGS "${source}" includes REGEX "^[ \t]*#[ \t]*include[ \t]+\"StdInc\\.h\"")
            if(NOT includes)
                set_source_files_properties("${source}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
            endif()
        endif()
    endforeach()
endfunction()

# --- Xerces -----------------------------------------------------------------------------------

# MTA/xerces-c_2_8.dll, also copied to server/. The sources are unmodified Xerces-C++ 2.8.0.
set(XERCES "${TP}/xerces/src/xercesc")
file(GLOB_RECURSE XERCES_SOURCES CONFIGURE_DEPENDS "${XERCES}/*.cpp")
# Leave out the COM wrapper, the old DOM and the code for other platforms and libraries.
list(FILTER XERCES_SOURCES EXCLUDE REGEX "/xercesc/(com|dom/deprecated|util/Compilers)/")
list(FILTER XERCES_SOURCES EXCLUDE REGEX "/util/MsgLoaders/(ICU|MsgCatalog|MsgFile)/")
list(FILTER XERCES_SOURCES EXCLUDE REGEX "/util/NetAccessors/(libWWW|MacOSURLAccess|MacOSURLAccessCF|Socket)/")
set(xerces_other_platforms ${XERCES_SOURCES})
list(FILTER xerces_other_platforms INCLUDE REGEX "/util/(Platforms|Transcoders)/")
list(FILTER xerces_other_platforms EXCLUDE REGEX "/(Win32PlatformUtils|Win32TransService)\\.cpp$")
list(REMOVE_ITEM XERCES_SOURCES ${xerces_other_platforms})
add_library(xerces SHARED ${XERCES_SOURCES} "${XERCES}/util/Platforms/Win32/Version.rc")
target_compile_definitions(xerces PRIVATE NDEBUG _WINDOWS _CRT_SECURE_NO_DEPRECATE PLATFORM_WIN32
    PROJ_XMLPARSER PROJ_XMLUTIL PROJ_PARSERS PROJ_SAX4C PROJ_SAX2 PROJ_DOM PROJ_VALIDATORS XML_SINGLEDLL
    XML_USE_WIN32_TRANSCODER XML_USE_WIN32_MSGLOADER XML_USE_NETACCESSOR_WINSOCK)
target_compile_options(xerces PRIVATE /W0)
target_include_directories(xerces PUBLIC "${TP}/xerces/src")
target_link_libraries(xerces PRIVATE ws2_32 advapi32)
mta_output(xerces MTA xerces-c_2_8)
# CEGUIWin32XMLSelectHack.cpp asks the linker for this name.
set_target_properties(xerces PROPERTIES ARCHIVE_OUTPUT_NAME xerces-c_2)
add_custom_command(TARGET xerces POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${MTA_DIST_DIR}/server"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:xerces>" "${MTA_DIST_DIR}/server"
    VERBATIM)

# --- CEGUI ------------------------------------------------------------------------------------

set(CEGUI_INCLUDES
    "${SRC}/CEGUIBase/include"
    "${TP}/freetype/include"
    "${TP}/xerces/src")

# CEGUIBase.dll
mta_sources(sources
    CEGUIBase/src/*.cpp
    CEGUIBase/src/elements/*.cpp
    CEGUIBase/src/falagard/*.cpp
    CEGUIBase/src/tinyxml/*.cpp
    CEGUIBase/src/pcre/chartables.c
    CEGUIBase/src/pcre/get.c
    CEGUIBase/src/pcre/maketables.c
    CEGUIBase/src/pcre/pcre.c
    CEGUIBase/src/pcre/pcreposix.c
    CEGUIBase/src/pcre/study.c)
# CEGUIWin32XMLSelectHack.cpp includes the XML parser in use; the parser sources are not compiled
# on their own.
list(FILTER sources EXCLUDE REGEX "CEGUI(Xerces|TinyXML)Parser\\.cpp$")
add_library(CEGUIBase SHARED ${sources} "${PROJECT_SOURCE_DIR}/cmake/freetype-crt-shim.c")
target_compile_definitions(CEGUIBase PRIVATE NDEBUG _WINDOWS _USRDLL CEGUIBASE_EXPORTS)
target_include_directories(CEGUIBase PRIVATE ${CEGUI_INCLUDES})
target_link_libraries(CEGUIBase PRIVATE
    "${TP}/freetype/lib/freetype2110.lib"
    xerces
    ${MTA_SYSTEM_LIBS})
# freetype2110.lib asks for the DLL runtime; keep the static one.
target_link_options(CEGUIBase PRIVATE /NODEFAULTLIB:msvcrt)
mta_output(CEGUIBase MTA CEGUIBase)

# CEGUIFalagardBase.dll
mta_sources(sources CEGUIFalagardBase/src/*.cpp)
add_library(CEGUIFalagardBase SHARED ${sources})
target_compile_definitions(CEGUIFalagardBase PRIVATE NDEBUG _WINDOWS _USRDLL FALAGARDBASE_EXPORTS)
target_include_directories(CEGUIFalagardBase PRIVATE "${SRC}/CEGUIFalagardBase/include" ${CEGUI_INCLUDES})
target_link_libraries(CEGUIFalagardBase PRIVATE CEGUIBase ${MTA_SYSTEM_LIBS})
mta_output(CEGUIFalagardBase MTA CEGUIFalagardBase)

# DirectX9GUIRenderer.dll
mta_sources(sources DirectX9GUIRenderer/src/*.cpp)
add_library(DirectX9GUIRenderer SHARED ${sources})
target_compile_definitions(DirectX9GUIRenderer PRIVATE NDEBUG _WINDOWS _USRDLL DIRECTX9_GUIRENDERER_EXPORTS)
target_include_directories(DirectX9GUIRenderer PRIVATE
    "${SRC}/DirectX9GUIRenderer/include"
    ${CEGUI_INCLUDES}
    "${TP}/dxsdk/Include")
target_link_libraries(DirectX9GUIRenderer PRIVATE
    CEGUIBase
    "${TP}/dxsdk/Lib/x86/d3dx9.lib"
    "${TP}/dxsdk/Lib/x86/dxerr9.lib"
    legacy_stdio_definitions    # for the old dxerr9.lib
    ${MTA_SYSTEM_LIBS})
mta_output(DirectX9GUIRenderer MTA DirectX9GUIRenderer)

# --- Libraries --------------------------------------------------------------------------------

# libcurl, linked statically into core.dll
file(READ "${TP}/curl/lib/Makefile.inc" curl_makefile)
string(REGEX REPLACE "\\\\[ \t]*\r?\n" " " curl_makefile "${curl_makefile}")   # join continued lines
string(REGEX MATCH "CSOURCES[^\n]*" curl_csources "${curl_makefile}")
string(REGEX MATCHALL "[A-Za-z0-9_]+\\.c" curl_csources "${curl_csources}")
list(TRANSFORM curl_csources PREPEND "${TP}/curl/lib/")
add_library(libcurl STATIC ${curl_csources})
target_compile_options(libcurl PRIVATE /W0)
# Below Vista, the Windows SDK does not declare pollfd, which this libcurl defines itself.
target_compile_definitions(libcurl PRIVATE NDEBUG CURL_STATICLIB WIN32 BUILDING_LIBCURL HTTP_ONLY _WIN32_WINNT=0x0501)
target_include_directories(libcurl PRIVATE "${TP}/curl/lib" "${TP}/curl/include")
set_target_properties(libcurl PROPERTIES PREFIX "" ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")

# RakNet, used by both net.dll builds
file(GLOB RAKNET_SOURCES CONFIGURE_DEPENDS "${TP}/raknet/*.cpp")
# It relies on windows.h including stdlib.h, which WIN32_LEAN_AND_MEAN prevents.
set_source_files_properties("${TP}/raknet/RakPeer.cpp" PROPERTIES COMPILE_OPTIONS /FIstdlib.h)

# --- Client -----------------------------------------------------------------------------------

# Multi Theft Auto.exe
set(resource_dir "${PROJECT_BINARY_DIR}/loader_resources")
file(COPY "${PROJECT_SOURCE_DIR}/installer/mtaicon.ico" DESTINATION "${resource_dir}")
add_executable(loader WIN32 "${SRC}/Loader/Main.cpp" "${SRC}/Loader/Utils.cpp" "${SRC}/Loader/loader.rc")
target_compile_definitions(loader PRIVATE MTA_RELEASE COMPILE_FOR_SA)
target_compile_options(loader PRIVATE $<$<COMPILE_LANGUAGE:RC>:/l0x409;/dNDEBUG>)
target_include_directories(loader PRIVATE "${SRC}/Loader" "${resource_dir}")
target_link_libraries(loader PRIVATE shlwapi psapi ${MTA_SYSTEM_LIBS})
# Without a requestedExecutionLevel the loader shares gta_sa.exe's virtualized registry view when not elevated
target_link_options(loader PRIVATE /MANIFESTUAC:NO)
mta_output(loader "." "Multi Theft Auto")

# core.dll
mta_sources(sources
    Core/*.cpp
    Core/d3d/*.cpp
    Core/gui/*.cpp
    Core/model/*.cpp
    Core/tracking/*.cpp
    Shared/XML/*.cpp)
file(GLOB DETOURS_SOURCES CONFIGURE_DEPENDS "${TP}/detours/*.cpp")
add_library(core MODULE ${sources} ${DETOURS_SOURCES})    # exports nothing, so there is no import library
target_compile_definitions(core PRIVATE MTA_RELEASE _MBCS CURL_STATICLIB _WIN32_WINNT=0x0400)
target_include_directories(core PRIVATE
    "${SRC}/Core"
    "${SRC}/Core/sdk"
    "${SRC}/Shared"
    "${SRC}/GameSA/sdk"             # before Multiplayer/sdk, both have a game/ directory
    "${SRC}/Multiplayer/sdk"
    "${SRC}/Net/sdk"
    "${SRC}/CEGUIBase/include"
    "${SRC}/DirectX9GUIRenderer/include"
    "${TP}"
    "${TP}/curl/include"
    "${TP}/dxsdk/Include")
target_link_libraries(core PRIVATE
    shlwapi
    "${TP}/dxsdk/Lib/x86/d3dx9.lib"
    CEGUIBase
    DirectX9GUIRenderer
    libcurl
    wsock32
    xerces
    imagehlp
    winmm
    dxguid
    ${MTA_SYSTEM_LIBS})
mta_output(core MTA core)
mta_precompiled_header(core Core/StdInc.h)    # covers the smaller Core/gui/StdInc.h

# game_sa.dll
mta_sources(sources GameSA/*.cpp)
add_library(game_sa SHARED ${sources})
target_compile_definitions(game_sa PRIVATE MTA_RELEASE)
target_include_directories(game_sa PRIVATE "${SRC}/GameSA" "${SRC}/GameSA/sdk")
mta_output(game_sa MTA game_sa)
mta_precompiled_header(game_sa GameSA/StdInc.h)

# multiplayer_sa.dll
mta_sources(sources Multiplayer/*.cpp)
add_library(multiplayer_sa SHARED ${sources})
target_compile_options(multiplayer_sa PRIVATE /GS-)
target_compile_definitions(multiplayer_sa PRIVATE MTA_RELEASE)
target_include_directories(multiplayer_sa PRIVATE "${SRC}/Multiplayer" "${SRC}/Multiplayer/sdk")
mta_output(multiplayer_sa MTA multiplayer_sa)
mta_precompiled_header(multiplayer_sa Multiplayer/StdInc.h)

# MTA/net.dll
add_library(client_net SHARED
    "${SRC}/Net/CRealNet.cpp"
    "${SRC}/Net/Main.cpp"
    "${SRC}/Net/CRealNet.Packets.cpp"
    ${RAKNET_SOURCES})
target_compile_definitions(client_net PRIVATE NDEBUG _WINDOWS _USRDLL MTA_NET_CLIENT)
target_include_directories(client_net PRIVATE "${SRC}/Net" "${TP}")
target_link_options(client_net PRIVATE /BASE:0x10000000)
target_link_libraries(client_net PRIVATE ws2_32 ${MTA_SYSTEM_LIBS})
mta_output(client_net MTA net)
# mods/race/Client.dll
mta_sources(sources Race/*.cpp Race/logic/*.cpp Race/shared_logic/*.cpp)
add_library(race_client SHARED ${sources})
target_include_directories(race_client PRIVATE "${SRC}/Race" "${SRC}/Net")
target_link_libraries(race_client PRIVATE winmm ${MTA_SYSTEM_LIBS})
mta_output(race_client mods/race Client)
mta_precompiled_header(race_client Race/StdInc.h)

# mods/editor/Client.dll
mta_sources(sources MapEditor/editor/*.cpp MapEditor/shared_logic/*.cpp)
add_library(editor_client SHARED ${sources})
target_compile_definitions(editor_client PRIVATE NDEBUG)
target_include_directories(editor_client PRIVATE "${SRC}/MapEditor")
target_link_libraries(editor_client PRIVATE kernel32 user32 winmm)
mta_output(editor_client mods/editor Client)
mta_precompiled_header(editor_client MapEditor/StdInc.h)

# --- Server -----------------------------------------------------------------------------------

# server/MTA Server.exe
mta_sources(sources ServerCore/*.cpp ServerCore/sockets/*.cpp Shared/XML/*.cpp)
add_executable(server_core ${sources})
target_compile_definitions(server_core PRIVATE MTA_RELEASE)
target_include_directories(server_core PRIVATE "${SRC}/ServerCore" "${SRC}/Shared")
target_link_libraries(server_core PRIVATE xerces wsock32 ${MTA_SYSTEM_LIBS})
mta_output(server_core server "MTA Server")

# server/net.dll
add_library(server_net SHARED
    "${SRC}/ServerNetwork/CRealNetServer.cpp"
    "${SRC}/ServerNetwork/Main.cpp"
    "${SRC}/ServerNetwork/CRealNetServer.Packets.cpp"
    ${RAKNET_SOURCES})
target_compile_definitions(server_net PRIVATE NDEBUG _WINDOWS _USRDLL)
target_include_directories(server_net PRIVATE "${SRC}/ServerNetwork" "${TP}")
target_link_libraries(server_net PRIVATE wsock32 ${MTA_SYSTEM_LIBS})
mta_output(server_net server net)

# server/mods/race/race.dll
mta_sources(sources ServerRace/*.cpp ServerRace/packets/*.cpp ServerRace/utils/*.cpp)
add_library(server_race SHARED ${sources})
target_compile_definitions(server_race PRIVATE MTA_RELEASE)
target_include_directories(server_race PRIVATE "${SRC}/ServerRace" "${SRC}/ServerRace/sdk")
target_link_libraries(server_race PRIVATE "${TP}/ase/ASEQuerySDK.lib" wsock32 winmm ${MTA_SYSTEM_LIBS})
mta_output(server_race server/mods/race race)
mta_precompiled_header(server_race ServerRace/StdInc.h)

# These were built without stack cookies, unlike the other modules.
foreach(target CEGUIFalagardBase race_client editor_client)
    target_compile_options(${target} PRIVATE /GS-)
endforeach()
