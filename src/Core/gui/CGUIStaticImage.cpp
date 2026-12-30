/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIStaticImage.cpp
*  PURPOSE:     Static image
*
*****************************************************************************/

#include "StdInc.h"


CGUIStaticImage::CGUIStaticImage ( CGUI* pGUI, CGUIElement* pParent )
{
    m_pImagesetManager = pGUI->GetImagesetManager ();
    m_pImageset = NULL;
    m_pImage = NULL;
    m_pGUI = pGUI;
    m_bCreated = false;
    m_pTexture = pGUI->CreateTexture ();

    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = pGUI->GetWindowManager ()->createWindow ( "SharpHour/StaticImage", szUnique );
    m_pWindow->setDestroyedByParent ( false );
    m_pWindow->setRect ( CEGUI::Relative, CEGUI::Rect ( 0.00f, 0.00f, 1.00f, 1.00f ) );

    // If a parent is specified, add it to its children list, if not, add it as a child to the root window
    if ( pParent )
    {
        SetParent ( pParent );
    }
    else
    {
        pGUI->AddChild ( this );
    }
}


CGUIStaticImage::~CGUIStaticImage ( void )
{
    Clear ();

    m_pWindow->destroy ();
}


bool CGUIStaticImage::LoadFromFile ( const char* szFilename )
{
    m_pTexture->LoadFromFile ( szFilename );
    return LoadFromTexture ( m_pTexture );
}


bool CGUIStaticImage::LoadFromTexture ( CGUITexture* pTexture )
{
    CEGUI::Texture* pCEGUITexture = pTexture->GetTexture ();

    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    m_pGUI->GetUniqueName ( szUnique );

    // Create an imageset with one image of the size of the texture
    m_pImageset = m_pImagesetManager->createImageset ( szUnique, pCEGUITexture );

    m_pGUI->GetUniqueName ( szUnique );
    m_pImageset->defineImage ( szUnique, CEGUI::Point ( 0, 0 ), CEGUI::Size ( pCEGUITexture->getWidth (), pCEGUITexture->getHeight () ), CEGUI::Point ( 0, 0 ) );
    m_pImage = &m_pImageset->getImage ( szUnique );

    // Set the image just loaded as the image to be drawn for the widget
    reinterpret_cast < CEGUI::StaticImage* > ( m_pWindow )->setImage ( m_pImage );

    m_bCreated = true;
    return true;
}


void CGUIStaticImage::SetFrameEnabled ( bool bFrameEnabled )
{
    reinterpret_cast < CEGUI::StaticImage* > ( m_pWindow )->setFrameEnabled ( bFrameEnabled );
}


const CEGUI::Image* CGUIStaticImage::GetDirectImage ( void )
{
    return reinterpret_cast < CEGUI::StaticImage* > ( m_pWindow )->getImage ();
}


void CGUIStaticImage::Clear ( void )
{
    // Release the image before its texture
    reinterpret_cast < CEGUI::StaticImage* > ( m_pWindow )->setImage ( NULL );
    if ( m_pImageset )
        m_pImageset->undefineAllImages ();

    m_pTexture->Clear ();
    m_bCreated = false;
}
