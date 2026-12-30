/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/net.dll
*  FILE:        Main.cpp
*  PURPOSE:     Module entry point and exports
*
*****************************************************************************/

#include <windows.h>
#include "CRealNet.h"

static CRealNet* g_pNet = 0;

extern "C" __declspec(dllexport) CNet* InitNetInterface ( void )
{
    g_pNet = new CRealNet;
    return g_pNet;
}


extern "C" __declspec(dllexport) void ReleaseNetInterface ( void )
{
    if ( g_pNet )
    {
        delete g_pNet;
        g_pNet = 0;
    }
}


BOOL APIENTRY DllMain ( HANDLE hModule, DWORD dwReason, LPVOID lpReserved )
{
    if ( dwReason == DLL_PROCESS_ATTACH )
    {
    }
    else if ( dwReason == DLL_PROCESS_DETACH )
    {
        ReleaseNetInterface ();
    }

    return TRUE;
}
