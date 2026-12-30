/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CDirect3DHook8.cpp
*  PURPOSE:     Function hooker for Direct3D 8
*  DEVELOPERS:  Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

// The singleton checks of this file are not in the original
#define NDEBUG

#include "CDirect3DHook8.h"
#include "CPEHookUtils.h"
#include "CProxyDirect3D8.h"

template<> CDirect3DHook8 * CSingleton< CDirect3DHook8 >::m_pSingleton = NULL;

CDirect3DHook8::CDirect3DHook8 ( )
{
    m_pfnDirect3DCreate8 = NULL;
}

CDirect3DHook8::~CDirect3DHook8 ( )
{
    m_pfnDirect3DCreate8 = NULL;
}

bool CDirect3DHook8::ApplyHook ( )
{
    CPEHookUtils    HookUtils;
    HMODULE         hModule = GetModuleHandle ( NULL );

    // Hook Direct3DCreate8. The previous address is not kept, so the hook could not work.
    HookUtils.WriteIATAddress ( "D3D8.DLL", "Direct3DCreate8", hModule, API_Direct3DCreate8 );

    return true;
}

bool CDirect3DHook8::RemoveHook ( )
{
    CPEHookUtils    HookUtils;

    // Make sure we should be doing this.
    if ( m_pfnDirect3DCreate8 != NULL )
    {
        HMODULE hModule = GetModuleHandle ( NULL );

        // Unhook Direct3DCreate8.
        HookUtils.WriteIATAddress ( "D3D8.DLL", "Direct3DCreate8", hModule, m_pfnDirect3DCreate8 );

        // Unset our hook variable.
        m_pfnDirect3DCreate8 = NULL;
    }

    return true;
}

IUnknown * CDirect3DHook8::API_Direct3DCreate8 ( UINT SDKVersion )
{
    CDirect3DHook8 *    pThis;
    CProxyDirect3D8 *   pNewProxy;

    // Get our self instance.
    pThis = CDirect3DHook8::GetSingletonPtr ( );

    // Create our interface.
    pThis->m_pDevice = pThis->m_pfnDirect3DCreate8 ( SDKVersion );

    // Create a proxy device.
    pNewProxy = new CProxyDirect3D8 ( static_cast < IDirect3D8 * > ( pThis->m_pDevice ) );

    return pNewProxy;
}
