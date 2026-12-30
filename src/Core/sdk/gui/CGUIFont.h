/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIFont.h
*  PURPOSE:     Font
*
*****************************************************************************/

#ifndef __CGUIFONT_H
#define __CGUIFONT_H

class CGUI;

class CGUIFont
{
public:
                        CGUIFont                ( CGUI* pGUI, const char* szFontFile, unsigned int uiSize, unsigned int uiFlags );

    void                SetNativeResolution     ( int iX, int iY );
    float               GetTextExtent           ( const char* szText, float fScale = 1.0f );

    CEGUI::Font*        GetFont                 ( void );

private:
    CEGUI::Font*        m_pFont;
    CEGUI::FontManager* m_pFontManager;
};

#endif
