# Targets built with Visual C++ .NET 2003 SP1.

# core.dll
mta_sources(sources
    Core/*.cpp
    Core/d3d/*.cpp
    Core/detours/*.cpp
    Core/gui/*.cpp
    Core/model/*.cpp
    Core/tracking/*.cpp
    Core/xml/*.cpp)
add_library(core SHARED ${sources})
mta_compile(core)
target_compile_definitions(core PRIVATE MTA_RELEASE _MBCS CURL_STATICLIB _WIN32_WINNT=0x0400)
target_include_directories(core PRIVATE
    "${SRC}/Core"
    "${SRC}/Core/sdk"
    "${SRC}/GameSA/sdk"             # before Multiplayer/sdk, both have a game/ directory
    "${SRC}/Multiplayer/sdk"
    "${SRC}/Net/sdk"
    "${SRC}/CEGUIBase/include"
    "${SRC}/DirectX9GUIRenderer/include"
    "${TP}/curl/include"
    "${TP}/xerces-c/include"
    "${TP}/dxsdk-2007/Include")
target_link_options(core PRIVATE /SAFESEH:NO)
target_link_libraries(core PRIVATE
    shlwapi
    "${TP}/dxsdk-2007/Lib/x86/d3dx9.lib"
    "${MTA_LIB_DIR}/CEGUIBase.lib"
    "${MTA_LIB_DIR}/DirectX9GUIRenderer.lib"
    "${MTA_LIB_DIR}/libcurl.lib"
    wsock32
    "${TP}/cegui-deps-xerces/dependencies/lib/xerces-c_2.lib"
    imagehlp
    winmm
    dxguid
    ${MTA_SYSTEM_LIBS})
mta_output(core MTA core)

# game_sa.dll
mta_sources(sources GameSA/*.cpp)
add_library(game_sa SHARED ${sources})
mta_compile(game_sa)
target_compile_definitions(game_sa PRIVATE MTA_RELEASE)
target_include_directories(game_sa PRIVATE "${SRC}/GameSA" "${SRC}/GameSA/sdk")
target_link_libraries(game_sa PRIVATE kernel32 user32)
mta_output(game_sa MTA game_sa)

# multiplayer_sa.dll
mta_sources(sources Multiplayer/*.cpp)
add_library(multiplayer_sa SHARED ${sources})
mta_compile(multiplayer_sa NO_GS)
target_compile_options(multiplayer_sa PRIVATE /GS-)
target_compile_definitions(multiplayer_sa PRIVATE MTA_RELEASE)
target_include_directories(multiplayer_sa PRIVATE "${SRC}/Multiplayer" "${SRC}/Multiplayer/sdk")
target_link_libraries(multiplayer_sa PRIVATE kernel32 user32)
mta_output(multiplayer_sa MTA multiplayer_sa)

# MTA/net.dll
include("${CMAKE_CURRENT_LIST_DIR}/raknet.cmake")
add_library(client_net SHARED
    "${SRC}/Net/CRealNet.cpp"
    "${SRC}/Net/Main.cpp"
    "${SRC}/Net/CRealNet.Packets.cpp"
    ${RAKNET_SOURCES})
mta_compile(client_net)
target_compile_definitions(client_net PRIVATE NDEBUG _WINDOWS _USRDLL MTA_NET_CLIENT)
target_include_directories(client_net PRIVATE "${SRC}/Net" "${SRC}/ServerNetwork")
target_link_options(client_net PRIVATE /BASE:0x10000000)
target_link_libraries(client_net PRIVATE ws2_32 ${MTA_SYSTEM_LIBS})
mta_output(client_net MTA net)

# Multi Theft Auto.exe
set(resource_dir "${PROJECT_BINARY_DIR}/loader_resources")
file(COPY "${PROJECT_SOURCE_DIR}/installer/mtaicon.ico" DESTINATION "${resource_dir}")
add_executable(loader WIN32 "${SRC}/Loader/Main.cpp" "${SRC}/Loader/Utils.cpp" "${SRC}/Loader/loader.rc")
mta_compile(loader RUNTIME /ML)
target_compile_definitions(loader PRIVATE MTA_RELEASE COMPILE_FOR_SA)
target_compile_options(loader PRIVATE $<$<COMPILE_LANGUAGE:RC>:/l0x409 /dNDEBUG>)
target_include_directories(loader PRIVATE "${SRC}/Loader" "${resource_dir}")
target_link_libraries(loader PRIVATE shlwapi psapi ${MTA_SYSTEM_LIBS})
mta_output(loader "." "Multi Theft Auto")
