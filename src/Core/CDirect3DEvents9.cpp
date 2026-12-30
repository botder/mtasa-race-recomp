/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CDirect3DEvents9.cpp
*  PURPOSE:     Direct3D 9 events class
*  DEVELOPERS:  Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

// The singleton checks of this file are not in the original
#define NDEBUG

#include "StdInc.h"

CGUI*              g_pGUI = NULL;
CModelManager*          g_pModelManager = NULL;
CModelObjectManager*    g_pModelObjectManager = NULL;

void CDirect3DEvents9::OnDirect3DDeviceCreate ( IDirect3DDevice9 *pDevice )
{
    // Create the model managers
    g_pModelManager = new CModelManager ( pDevice );
    g_pModelObjectManager = new CModelObjectManager;

    // Create the GUI manager
    g_pGUI = new CGUI ( pDevice );

    // Create the GUI elements
    CLocalGUI::GetSingleton ().CreateObjects ( g_pGUI );
}

void CDirect3DEvents9::OnDirect3DDeviceDestroy ( IDirect3DDevice9 *pDevice )
{
    // Unload the current mod
    CModManager::GetSingleton ().Unload ();

    // Destroy the GUI elements
    CLocalGUI::GetSingleton ().DestroyObjects ();

    // Destroy the GUI manager
    SAFE_DELETE ( g_pGUI );

    // Destroy the model managers
    SAFE_DELETE ( g_pModelObjectManager );
    SAFE_DELETE ( g_pModelManager );
}

void CDirect3DEvents9::OnBeginScene ( IDirect3DDevice9 *pDevice )
{
    // Notify core
    CCore::GetSingleton ().DoPreFramePulse ();
}

void CDirect3DEvents9::OnEndScene ( IDirect3DDevice9 *pDevice )
{
}

void CDirect3DEvents9::OnInvalidate ( IDirect3DDevice9 *pDevice )
{
    // Release the textures of the models
    if ( g_pModelManager )
    {
        g_pModelManager->ReleaseTextures ();
    }

    // Notify gui
    CLocalGUI::GetSingleton ().Invalidate ();
}

void CDirect3DEvents9::OnRestore ( IDirect3DDevice9 *pDevice )
{
    // Restore the textures of the models
    if ( g_pModelManager )
    {
        g_pModelManager->ReloadTextures ();
    }

    // Restore the GUI
    CLocalGUI::GetSingleton ().Restore ();
}

void CDirect3DEvents9::OnPresent ( IDirect3DDevice9 *pDevice )
{
    // Start a new scene. This isn't ideal and is not really recommended by MSDN.
    // I tried disabling EndScene from GTA and just end it after this code ourselves
    // before present, but that caused graphical issues randomly with the sky.
    pDevice->BeginScene ();

    // Notify core
    CCore::GetSingleton ().DoPostFramePulse ();

    // Create a state block.
    IDirect3DStateBlock9 * pDeviceState = NULL;
    pDevice->CreateStateBlock ( D3DSBT_ALL, &pDeviceState );

    // Draw the models
    if ( g_pModelObjectManager->Count () > 0 )
    {
        g_pModelManager->BeginDraw ();
        g_pModelObjectManager->Draw ();
        g_pModelManager->EndDraw ();
    }

    // Draw the GUI
    CLocalGUI::GetSingleton ().Draw ();

    // Restore the render states
    if ( pDeviceState )
    {
        pDeviceState->Apply ( );
        pDeviceState->Release ( );
    }

    // End the scene that we started.
    pDevice->EndScene ();
}
