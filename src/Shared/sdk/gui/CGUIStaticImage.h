/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIStaticImage.h
*  PURPOSE:     Static image
*
*****************************************************************************/

#ifndef __CGUISTATICIMAGE_H
#define __CGUISTATICIMAGE_H

#include "CGUIElement.h"

class CGUITexture;

class CGUIStaticImage : public CGUIElement
{
public:
                    CGUIStaticImage         ( CGUI* pGUI, CGUIElement* pParent );
                    ~CGUIStaticImage        ( void );

    bool            LoadFromFile            ( const char* szFilename );
    bool            LoadFromTexture         ( CGUITexture* pTexture );
    void            Clear                   ( void );

    void            SetFrameEnabled         ( bool bFrameEnabled );

    const CEGUI::Image* GetDirectImage      ( void );

private:
    CGUI*                   m_pGUI;             // +0x08
    CGUITexture*            m_pTexture;
    CEGUI::ImagesetManager* m_pImagesetManager; // +0x10
    CEGUI::Imageset*        m_pImageset;
    const CEGUI::Image*     m_pImage;           // +0x18
    bool                    m_bCreated;
};

#endif
