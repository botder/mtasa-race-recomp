/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CGraphics.cpp
*  PURPOSE:     Drawing functions for mods
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

CGraphics::CGraphics ( CLocalGUI* pGUI )
{
    m_pGUI = pGUI;
    m_pFont = NULL;
    m_bIsDrawing = false;
}


CGraphics::~CGraphics ( void )
{
}


void CGraphics::BeginDrawing ( void )
{
    if ( !m_bIsDrawing )
    {
        m_pGUI->GetRenderingLibrary ()->UTIL_CaptureDeviceState ( );
        m_pGUI->GetRenderingLibrary ()->BeginDrawing ();
        m_bIsDrawing = true;
    }
}


void CGraphics::EndDrawing ( void )
{
    if ( m_bIsDrawing )
    {
        m_pGUI->GetRenderingLibrary ()->EndDrawing ();
        m_pGUI->GetRenderingLibrary ()->UTIL_RestoreDeviceState ( );
        m_bIsDrawing = false;
    }
}


int CGraphics::GetTextExtent ( const char* szText, float fScale )
{
    // If we got a font, use it to calculate the extent of the given text
    if ( m_pFont )
    {
        return static_cast < int > ( m_pFont->getTextExtent ( szText, fScale / 2 ) );
    }

    return 0;
}


int CGraphics::GetTextHeight ( float fScale )
{
    if ( m_pFont )
    {
        return static_cast < int > ( m_pFont->getFontHeight ( fScale / 2 ) );
    }

    return 0;
}


void CGraphics::DrawText ( int iLeft, int iTop, int iRight, int iBottom, unsigned long ulColor, const char* szText, float fScale, unsigned long ulFormat )
{
    if ( !szText )
        return;

    // Create a font?
    if ( !m_pFont )
    {
        try
        {
            // Load it
            m_pFont = m_pGUI->GetGUI ()->GetFontManager ()->createFont ( "tempfittefont", GetMtaPath ( "datafiles\\fonts\\arial.ttf" ).c_str (), 18, 0, "" );
            m_pFont->setAntiAliased ( true );
            m_pFont->setNativeResolution ( CEGUI::Size ( 800, 600 ) );
            m_pFont->setAutoScalingEnabled ( true );
        }
        catch ( CEGUI::Exception )
        {
            // Prevent invalid file from crashing us
            static bool bHasWarned = false;
            if ( !bHasWarned )
            {
                m_pGUI->GetConsole ()->Echo ( "WARNING: arial.ttf could not be located. No text is drawn." );
                bHasWarned = true;
            }

            return;
        }
    }

    // Start drawing
    BeginSingleDrawing ( );

    // A fixed clip rectangle would hide text on high resolutions
    CEGUI::Rect clipRect ( 0, 0, static_cast < float > ( GetViewportWidth () ), static_cast < float > ( GetViewportHeight () ) );

    // Draw it
    if ( ulFormat & DT_CENTER )
    {
        m_pFont->drawText ( szText, CEGUI::Rect ( iLeft, iTop, iRight, iBottom ), 1.0f, clipRect, CEGUI::Centred, CEGUI::ColourRect ( CEGUI::colour ( ulColor ) ), fScale / 2, fScale / 2 );
    }
    else if ( ulFormat & DT_RIGHT )
    {
        m_pFont->drawText ( szText, CEGUI::Rect ( iLeft, iTop, iRight, iBottom ), 1.0f, clipRect, CEGUI::RightAligned, CEGUI::ColourRect ( CEGUI::colour ( ulColor ) ), fScale / 2, fScale / 2 );
    }
    else
    {
        m_pFont->drawText ( szText, CEGUI::Rect ( iLeft, iTop, iRight, iBottom ), 1.0f, clipRect, CEGUI::LeftAligned, CEGUI::ColourRect ( CEGUI::colour ( ulColor ) ), fScale / 2, fScale / 2 );
    }

    // End drawing
    EndSingleDrawing ( );
}


void CGraphics::DrawText2D ( int iX, int iY, unsigned long ulColor, const char* szText, float fScale )
{
    // Start drawing
    BeginSingleDrawing ();

    // Draw the text
    m_pGUI->GetRenderingLibrary ()->DrawText2D ( static_cast < float > ( iX ), static_cast < float > ( iY ), ulColor, szText, fScale );

    // End drawing
    EndSingleDrawing ();
}


void CGraphics::DrawText3D ( float fX, float fY, float fZ, unsigned long ulColor, const char* szText, float fScale )
{
    // Initialize ViewMatrix
    D3DMATRIX ViewMatrix;
    memset ( &ViewMatrix, 0, sizeof ( D3DMATRIX ) );

    // Get the view matrix for billboarding calculation by DrawText3D.
    CDirect3DData::GetSingleton ( ).GetTransform ( D3DTS_VIEW, &ViewMatrix );

    // Start drawing
    BeginSingleDrawing ( );

    // Draw this text.
    m_pGUI->GetRenderingLibrary ( )->DrawText3D ( fX, fY, fZ, &ViewMatrix, ulColor, szText, fScale );

    // End drawing
    EndSingleDrawing ( );
}


void CGraphics::DrawLine ( float fX1, float fY1, float fZ1, float fX2, float fY2, float fZ2, unsigned long ulColor )
{
    // Start drawing
    BeginSingleDrawing ( );

    // Draw the line
    m_pGUI->GetRenderingLibrary ()->DrawLine ( fX1, fY1, fZ1, fX2, fY2, fZ2, ulColor );

    // End drawing
    EndSingleDrawing ( );
}


void CGraphics::Render3DSprite ( float fX, float fY, float fZ, float fScale, unsigned long ulColor )
{
    // Initialize ViewMatrix
    D3DXMATRIX ViewMatrix;
    memset ( &ViewMatrix, 0, sizeof ( D3DXMATRIX ) );

    // Get the view matrix for billboarding calculation by DrawText3D.
    CDirect3DData::GetSingleton ( ).GetTransform ( D3DTS_VIEW, &ViewMatrix );

    // Begin drawing
    BeginSingleDrawing ();

    // Render it
    m_pGUI->GetRenderingLibrary ()->Render3DSprite ( NULL, 1.0f, &D3DXVECTOR3 ( fX, fY, fZ ), &ViewMatrix, ulColor );

    // End drawing
    EndSingleDrawing ();
}


unsigned int CGraphics::GetViewportWidth ( void )
{
    return CDirect3DData::GetSingleton ().GetViewportWidth ();
}


unsigned int CGraphics::GetViewportHeight ( void )
{
    return CDirect3DData::GetSingleton ().GetViewportHeight ();
}


void CGraphics::BeginSingleDrawing ( void )
{
    // Begin drawing if we're not already
    if ( !m_bIsDrawing )
    {
        m_pGUI->GetRenderingLibrary ()->UTIL_CaptureDeviceState ( );
        m_pGUI->GetRenderingLibrary ()->BeginDrawing ();
    }
}


void CGraphics::EndSingleDrawing ( void )
{
    // End drawing if nobody else is drawing
    if ( !m_bIsDrawing )
    {
        m_pGUI->GetRenderingLibrary ()->EndDrawing ();
        m_pGUI->GetRenderingLibrary ()->UTIL_RestoreDeviceState ( );
    }
}
