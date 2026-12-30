/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CVerifyModule.cpp
*  PURPOSE:     Loader of the verification module
*
*****************************************************************************/

#include "StdInc.h"

static HMODULE g_hVerifyModule = NULL;

void CVerifyModule::Cleanup ( void )
{
    if ( g_hVerifyModule )
    {
        FreeLibrary ( g_hVerifyModule );
    }
}
