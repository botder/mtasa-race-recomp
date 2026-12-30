/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUITexture.cpp
*  PURPOSE:     Texture
*
*****************************************************************************/

#include "StdInc.h"


CGUITexture::CGUITexture ( CGUI* pGUI )
{
    m_pRenderer = pGUI->GetRenderer ();
    m_pTexture = m_pRenderer->createTexture ();
}


void CGUITexture::LoadFromFile ( const char* szFilename )
{
    m_pTexture->loadFromFile ( szFilename, "" );
}


void CGUITexture::Clear ( void )
{
    m_pRenderer->destroyTexture ( m_pTexture );
    m_pTexture = m_pRenderer->createTexture ();
}


CEGUI::Texture* CGUITexture::GetTexture ( void )
{
    return m_pTexture;
}
