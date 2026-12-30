/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUITexture.h
*  PURPOSE:     Texture
*
*****************************************************************************/

#ifndef __CGUITEXTURE_H
#define __CGUITEXTURE_H

class CGUI;

class CGUITexture
{
public:
                        CGUITexture     ( CGUI* pGUI );

    void                LoadFromFile    ( const char* szFilename );
    void                Clear           ( void );

    CEGUI::Texture*     GetTexture      ( void );

private:
    CEGUI::Renderer*    m_pRenderer;
    CEGUI::Texture*     m_pTexture;
};

#endif
