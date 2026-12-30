/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        MtaPath.cpp
*  PURPOSE:     Location of the client files
*
*****************************************************************************/

#include "StdInc.h"

std::string GetMtaDirectory ( void )
{
    // The allocation holding this function starts at the module handle of core.dll
    MEMORY_BASIC_INFORMATION Info;
    VirtualQuery ( (LPCVOID)&GetMtaDirectory, &Info, sizeof ( Info ) );

    char szPath [ MAX_PATH ];
    GetModuleFileName ( (HMODULE)Info.AllocationBase, szPath, MAX_PATH );
    PathRemoveFileSpec ( szPath );
    return szPath;
}


std::string GetMtaPath ( const char* szFile )
{
    return GetMtaDirectory () + "\\" + szFile;
}
