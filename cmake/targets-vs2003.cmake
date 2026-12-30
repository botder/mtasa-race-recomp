# Targets built with Visual C++ .NET 2003 (no service pack).

set(CEGUI_INCLUDES
    "${SRC}/CEGUIBase/include"
    "${TP}/cegui-deps-common/dependencies/include"
    "${TP}/cegui-deps-xerces/dependencies/include")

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
# CEGUIWin32XMLSelectHack.cpp includes the XML parser in use; as in CEGUI's VC++ 7.1 project,
# the parser sources are not compiled on their own.
list(FILTER sources EXCLUDE REGEX "CEGUI(Xerces|TinyXML)Parser\\.cpp$")
add_library(CEGUIBase SHARED ${sources})
mta_compile(CEGUIBase RUNTIME /MD)
target_compile_definitions(CEGUIBase PRIVATE NDEBUG _WINDOWS _USRDLL CEGUIBASE_EXPORTS)
target_include_directories(CEGUIBase PRIVATE ${CEGUI_INCLUDES})
target_link_libraries(CEGUIBase PRIVATE
    "${TP}/cegui-deps-common/dependencies/lib/freetype2110.lib"
    "${TP}/cegui-deps-xerces/dependencies/lib/xerces-c_2.lib"
    ${MTA_SYSTEM_LIBS})
mta_output(CEGUIBase MTA CEGUIBase)

# CEGUIFalagardBase.dll
mta_sources(sources CEGUIFalagardBase/src/*.cpp)
add_library(CEGUIFalagardBase SHARED ${sources})
mta_compile(CEGUIFalagardBase RUNTIME /MD NO_GS)
target_compile_definitions(CEGUIFalagardBase PRIVATE NDEBUG _WINDOWS _USRDLL FALAGARDBASE_EXPORTS)
target_include_directories(CEGUIFalagardBase PRIVATE "${SRC}/CEGUIFalagardBase/include" ${CEGUI_INCLUDES})
target_link_libraries(CEGUIFalagardBase PRIVATE CEGUIBase ${MTA_SYSTEM_LIBS})
mta_output(CEGUIFalagardBase MTA CEGUIFalagardBase)

# DirectX9GUIRenderer.dll
mta_sources(sources DirectX9GUIRenderer/src/*.cpp)
add_library(DirectX9GUIRenderer SHARED ${sources})
mta_compile(DirectX9GUIRenderer RUNTIME /MD)
target_compile_definitions(DirectX9GUIRenderer PRIVATE NDEBUG _WINDOWS _USRDLL DIRECTX9_GUIRENDERER_EXPORTS)
target_include_directories(DirectX9GUIRenderer PRIVATE
    "${SRC}/DirectX9GUIRenderer/include"
    ${CEGUI_INCLUDES}
    "${TP}/dxsdk-2005/Include")
target_link_libraries(DirectX9GUIRenderer PRIVATE
    CEGUIBase
    "${TP}/dxsdk-2005/Lib/x86/d3dx9.lib"
    "${TP}/dxsdk-2005/Lib/x86/dxerr9.lib"
    ${MTA_SYSTEM_LIBS})
mta_output(DirectX9GUIRenderer MTA DirectX9GUIRenderer)

# libcurl, linked statically into core.dll
file(READ "${TP}/curl/lib/Makefile.inc" curl_makefile)
string(REGEX REPLACE "\\\\[ \t]*\r?\n" " " curl_makefile "${curl_makefile}")   # join continued lines
string(REGEX MATCH "CSOURCES[^\n]*" curl_csources "${curl_makefile}")
string(REGEX MATCHALL "[A-Za-z0-9_]+\\.c" curl_csources "${curl_csources}")
list(TRANSFORM curl_csources PREPEND "${TP}/curl/lib/")
add_library(libcurl STATIC ${curl_csources})
target_compile_options(libcurl PRIVATE /O2 /MT /GS /W0)
target_compile_definitions(libcurl PRIVATE NDEBUG CURL_STATICLIB WIN32 BUILDING_LIBCURL HTTP_ONLY)
target_include_directories(libcurl PRIVATE "${TP}/curl/lib" "${TP}/curl/include")
set_target_properties(libcurl PROPERTIES PREFIX "" ARCHIVE_OUTPUT_DIRECTORY "${MTA_LIB_DIR}")

# mods/race/Client.dll
mta_sources(sources Race/*.cpp Race/logic/*.cpp Race/shared_logic/*.cpp)
add_library(race_client SHARED ${sources})
mta_compile(race_client NO_GS)
target_include_directories(race_client PRIVATE "${SRC}/Race" "${SRC}/Net")
target_link_libraries(race_client PRIVATE winmm ${MTA_SYSTEM_LIBS})
mta_output(race_client mods/race Client)

# mods/editor/Client.dll
mta_sources(sources MapEditor/editor/*.cpp MapEditor/shared_logic/*.cpp)
add_library(editor_client SHARED ${sources})
mta_compile(editor_client NO_GS)
target_compile_definitions(editor_client PRIVATE NDEBUG)
target_include_directories(editor_client PRIVATE "${SRC}/MapEditor")
target_link_libraries(editor_client PRIVATE kernel32 user32 winmm)
mta_output(editor_client mods/editor Client)

# server/MTA Server.exe
mta_sources(sources ServerCore/*.cpp ServerCore/sockets/*.cpp ServerCore/xml/*.cpp)
add_executable(server_core ${sources})
mta_compile(server_core)
target_compile_definitions(server_core PRIVATE MTA_RELEASE)
target_include_directories(server_core PRIVATE "${SRC}/ServerCore" "${TP}/xerces-c/include")
target_link_libraries(server_core PRIVATE
    "${TP}/cegui-deps-xerces/dependencies/lib/xerces-c_2.lib" wsock32 ${MTA_SYSTEM_LIBS})
mta_output(server_core server "MTA Server")

# server/net.dll
include("${CMAKE_CURRENT_LIST_DIR}/raknet.cmake")
add_library(server_net SHARED
    "${SRC}/ServerNetwork/CRealNetServer.cpp"
    "${SRC}/ServerNetwork/Main.cpp"
    "${SRC}/ServerNetwork/CRealNetServer.Packets.cpp"
    ${RAKNET_SOURCES})
mta_compile(server_net)
target_compile_definitions(server_net PRIVATE NDEBUG _WINDOWS _USRDLL)
target_include_directories(server_net PRIVATE "${SRC}/ServerNetwork" "${TP}")
target_link_libraries(server_net PRIVATE wsock32 ${MTA_SYSTEM_LIBS})
mta_output(server_net server net)

# server/mods/race/race.dll
mta_sources(sources ServerRace/*.cpp ServerRace/packets/*.cpp ServerRace/utils/*.cpp)
add_library(server_race SHARED ${sources})
mta_compile(server_race)
target_compile_definitions(server_race PRIVATE MTA_RELEASE)
target_include_directories(server_race PRIVATE "${SRC}/ServerRace" "${SRC}/ServerRace/sdk")
target_link_libraries(server_race PRIVATE "${TP}/ase/ASEQuerySDK.lib" wsock32 winmm ${MTA_SYSTEM_LIBS})
mta_output(server_race server/mods/race race)
