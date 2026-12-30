/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        Server.cpp
*  PURPOSE:     Library entry point
*
*****************************************************************************/

#include "StdInc.h"
#include "CServer.h"

CServer* g_pServer = NULL;

extern "C" __declspec(dllexport) CServerBase* InitServer ( void )
{
    if ( g_pServer )
    {
        delete g_pServer;
        g_pServer = NULL;
    }
    g_pServer = new CServer;
    return g_pServer;
}

extern "C" __declspec(dllexport) void ReleaseServer ( void )
{
    if ( g_pServer )
    {
        delete g_pServer;
        g_pServer = NULL;
    }
}

BOOL WINAPI DllMain ( HINSTANCE hModule, DWORD dwReason, LPVOID lpReserved )
{
    if ( dwReason == DLL_PROCESS_DETACH )
    {
        ReleaseServer ();
    }
    return TRUE;
}
