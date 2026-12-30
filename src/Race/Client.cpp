/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        Client.cpp
*  PURPOSE:     Module entry point
*
*****************************************************************************/

#include "StdInc.h"

CClient* g_pClient = NULL;

void DumpUnfreed ( void );

extern "C" __declspec(dllexport) CClientBase* __cdecl InitClient ( void );

int WINAPI DllMain ( HINSTANCE hModule, DWORD dwReason, PVOID pvNothing )
{
    switch ( dwReason )
    {
        case DLL_PROCESS_ATTACH:
        {
            return TRUE;
        }

        case DLL_PROCESS_DETACH:
        {
            // Make sure the client is destroyed upon destruction
            if ( g_pClient )
            {
                delete g_pClient;
                g_pClient = NULL;
            }

            DumpUnfreed ();
            return TRUE;
        }
    }

    return FALSE;
}


CClientBase* __cdecl InitClient ( void )
{
    // Eventually create a client base interface
    if ( !g_pClient )
    {
        g_pClient = new CClient;
    }
    return g_pClient;
}


