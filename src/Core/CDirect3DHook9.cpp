/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CDirect3DHook9.cpp
*  PURPOSE:     Function hooker for Direct3D 9
*  DEVELOPERS:  Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

// The singleton checks of this file are not in the original
#define NDEBUG

#include "StdInc.h"
#include "detours/detours.h"

template<> CDirect3DHook9 * CSingleton< CDirect3DHook9 >::m_pSingleton = NULL;

CDirect3DHook9::CDirect3DHook9 (  )
{

    m_pfnDirect3DCreate9 = NULL;
}

CDirect3DHook9::~CDirect3DHook9 ( )
{

    m_pfnDirect3DCreate9 = NULL;
}

bool CDirect3DHook9::ApplyHook ( )
{
    // Hook Direct3DCreate9.
    m_pfnDirect3DCreate9 = reinterpret_cast < pDirect3DCreate > ( DetourFunction ( DetourFindFunction ( "D3D9.DLL", "Direct3DCreate9" ),
                                                                  reinterpret_cast < PBYTE > ( API_Direct3DCreate9 ) ) );

    return true;
}

bool CDirect3DHook9::RemoveHook ( )
{
    // Make sure we should be doing this.
    if ( m_pfnDirect3DCreate9 != NULL )
    {
        // Unhook Direct3DCreate9.
        DetourRemove ( reinterpret_cast < PBYTE > ( m_pfnDirect3DCreate9 ),
                       reinterpret_cast < PBYTE > ( API_Direct3DCreate9  ) );

        // Unset our hook variable.
        m_pfnDirect3DCreate9 = NULL;
    }

    return true;
}

IUnknown * CDirect3DHook9::API_Direct3DCreate9 ( UINT SDKVersion )
{
    CDirect3DHook9 *    pThis;
    CProxyDirect3D9 *   pNewProxy;
    static bool         bLoadedModules;

    // A little hack to get past the loading time required to decrypt the gta
    // executable into memory...
    if ( !bLoadedModules )
    {
        CCore::GetSingleton ( ).CreateGame ( );
        CCore::GetSingleton ( ).CreateMultiplayer ( );
        CCore::GetSingleton ( ).CreateNetwork ( );
        bLoadedModules = true;
    }

    // Get our self instance.
    pThis = CDirect3DHook9::GetSingletonPtr ( );

    // Create our interface.
    pThis->m_pDevice = pThis->m_pfnDirect3DCreate9 ( SDKVersion );

    // Create a proxy device.
    pNewProxy = new CProxyDirect3D9 ( static_cast < IDirect3D9 * > ( pThis->m_pDevice ) );

    return pNewProxy;
}
