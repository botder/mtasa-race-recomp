#include "StdInc.h"

CClientBase* g_pClient = NULL;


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
            if ( g_pClient )
            {
                delete g_pClient;
                g_pClient = NULL;
            }

            return TRUE;
        }
    }

    return FALSE;
}


extern "C" __declspec ( dllexport ) CClientBase* __cdecl InitClient ( void )
{
    if ( !g_pClient )
    {
        g_pClient = new CClient;
    }
    return g_pClient;
}
