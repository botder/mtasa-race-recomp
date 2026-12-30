/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CDirect3DEvents8.cpp
*  PURPOSE:     Direct3D 8 events class
*  DEVELOPERS:  Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

// The singleton checks of this file are not in the original
#define NDEBUG

#include "CDirect3DEvents8.h"
#include "CCore.h"
#include "CLocalGUI.h"

void CDirect3DEvents8::OnDirect3DDeviceCreate ( IDirect3DDevice8 *pDevice )
{
}

void CDirect3DEvents8::OnDirect3DDeviceDestroy ( IDirect3DDevice8 *pDevice )
{
}

void CDirect3DEvents8::OnBeginScene ( IDirect3DDevice8 *pDevice )
{
    // Notify core
    CCore::GetSingleton ().DoPreFramePulse ();
}

void CDirect3DEvents8::OnEndScene ( IDirect3DDevice8 *pDevice )
{
    // Notify core
    CCore::GetSingleton ().DoPostFramePulse ();

    // Draw the GUI
    CLocalGUI::GetSingleton ().Draw ();
}

void CDirect3DEvents8::OnInvalidate ( IDirect3DDevice8 *pDevice )
{
    CLocalGUI::GetSingleton ().Invalidate ();
}

void CDirect3DEvents8::OnRestore ( IDirect3DDevice8 *pDevice )
{
    CLocalGUI::GetSingleton ().Restore ();
}
