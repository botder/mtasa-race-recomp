# Visual C++ .NET 2003 with Service Pack 1 (cl 13.10.6030).

get_filename_component(MTA_TC_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../toolchain/vs2003-sp1/Vc7" ABSOLUTE)

set(MTA_TC_BIN "${MTA_TC_ROOT}/bin")
set(MTA_TC_INCLUDE_DIRS
    "${MTA_TC_ROOT}/include"
    "${MTA_TC_ROOT}/atlmfc/include"
    "${MTA_TC_ROOT}/PlatformSDK/Include")
set(MTA_TC_LIB_DIRS
    "${MTA_TC_ROOT}/lib"
    "${MTA_TC_ROOT}/PlatformSDK/Lib")

include("${CMAKE_CURRENT_LIST_DIR}/msvc71.cmake")
