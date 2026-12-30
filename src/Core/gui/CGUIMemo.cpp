/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIMemo.cpp
*  PURPOSE:     Multi-line edit box
*
*****************************************************************************/

#include "StdInc.h"


CGUIMemo::CGUIMemo ( CGUI* pGUI, CGUIElement* pParent, const char* szText )
{
    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = pGUI->GetWindowManager ()->createWindow ( "SharpHour/MultiLineEditbox", szUnique );
    m_pWindow->setDestroyedByParent ( false );
    m_pWindow->setRect ( CEGUI::Relative, CEGUI::Rect ( 0.00f, 0.00f, 0.40f, 0.40f ) );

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


CGUIMemo::~CGUIMemo ( void )
{
    m_pWindow->destroy ();
}


void CGUIMemo::SetReadOnly ( bool bReadOnly )
{
    reinterpret_cast < CEGUI::MultiLineEditbox* > ( m_pWindow )->setReadOnly ( bReadOnly );
}


void CGUIMemo::SetCaratAtEnd ( void )
{
    reinterpret_cast < CEGUI::MultiLineEditbox* > ( m_pWindow )->setCaratIndex ( m_pWindow->getText ().length () );
}


void CGUIMemo::SetTextChangedHandler ( GUI_CALLBACK Callback )
{
    m_pWindow->subscribeEvent ( CEGUI::Window::EventTextChanged, Callback );
}
