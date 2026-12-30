/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/net.dll
*  FILE:        Main.cpp
*  PURPOSE:     Module entry point and exports
*
*****************************************************************************/

#include <windows.h>
#include "CRealNetServer.h"

static CRealNetServer* g_pNetServer = 0;

extern "C" __declspec(dllexport) CNetServer* InitNetServerInterface ( void )
{
    g_pNetServer = new CRealNetServer;
    return g_pNetServer;
}


extern "C" __declspec(dllexport) void ReleaseNetServerInterface ( void )
{
    if ( g_pNetServer )
    {
        delete g_pNetServer;
        g_pNetServer = 0;
    }
}


BOOL APIENTRY DllMain ( HANDLE hModule, DWORD dwReason, LPVOID lpReserved )
{
    if ( dwReason == DLL_PROCESS_ATTACH )
    {
    }
    else if ( dwReason == DLL_PROCESS_DETACH )
    {
        ReleaseNetServerInterface ();
    }

    return TRUE;
}
