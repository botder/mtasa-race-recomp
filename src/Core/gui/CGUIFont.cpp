/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIFont.cpp
*  PURPOSE:     Font
*
*****************************************************************************/

#include "StdInc.h"


CEGUI::Font* CGUIFont::GetFont ( void )
{
    return m_pFont;
}


void CGUIFont::SetNativeResolution ( int iX, int iY )
{
    m_pFont->setNativeResolution ( CEGUI::Size ( static_cast < float > ( iX ), static_cast < float > ( iY ) ) );
}


float CGUIFont::GetTextExtent ( const char* szText, float fScale )
{
    return m_pFont->getTextExtent ( szText, fScale );
}


CGUIFont::CGUIFont ( CGUI* pGUI, const char* szFontFile, unsigned int uiSize, unsigned int uiFlags )
{
    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Store the font manager and create a font with the given attributes
    m_pFontManager = pGUI->GetFontManager ();
    m_pFont = m_pFontManager->createFont ( szUnique, szFontFile, uiSize, uiFlags );

    // Define our glyphs
    m_pFont->defineFontGlyphs ( ( CEGUI::utf8* ) " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~" );

    // Set default attributes
    m_pFont->setNativeResolution ( CEGUI::Size ( 640, 480 ) );
    m_pFont->setAutoScalingEnabled ( true );
}
