# Visual C++ .NET 2003 without service pack (cl 13.10.3077).

get_filename_component(MTA_TC_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../toolchain/vs2003" ABSOLUTE)

set(MTA_TC_BIN "${MTA_TC_ROOT}/bin")
set(MTA_TC_INCLUDE_DIRS
    "${MTA_TC_ROOT}/include"
    "${MTA_TC_ROOT}/atlmfc/include"
    "${MTA_TC_ROOT}/PlatformSDK/include")
set(MTA_TC_LIB_DIRS
    "${MTA_TC_ROOT}/lib"
    "${MTA_TC_ROOT}/PlatformSDK/lib")

include("${CMAKE_CURRENT_LIST_DIR}/msvc71.cmake")
