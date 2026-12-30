/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIEdit.cpp
*  PURPOSE:     Edit box
*
*****************************************************************************/

#include "StdInc.h"


CGUIEdit::CGUIEdit ( CGUI* pGUI, CGUIElement* pParent, const char* szText )
{
    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = pGUI->GetWindowManager ()->createWindow ( "SharpHour/Editbox", szUnique );
    m_pWindow->setDestroyedByParent ( false );
    m_pWindow->setRect ( CEGUI::Relative, CEGUI::Rect ( 0.00f, 0.00f, 0.30f, 0.20f ) );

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


CGUIEdit::~CGUIEdit ( void )
{
    m_pWindow->destroy ();
}


void CGUIEdit::SetMasked ( bool bMasked )
{
    reinterpret_cast < CEGUI::Editbox* > ( m_pWindow )->setTextMasked ( bMasked );
}


void CGUIEdit::SetMaxLength ( unsigned int uiMaxLength )
{
    reinterpret_cast < CEGUI::Editbox* > ( m_pWindow )->setMaxTextLength ( uiMaxLength );
}


void CGUIEdit::SetCaratAtEnd ( void )
{
    reinterpret_cast < CEGUI::Editbox* > ( m_pWindow )->setCaratIndex ( GetText ().length () );
}


void CGUIEdit::SetTextAcceptedHandler ( GUI_CALLBACK Callback )
{
    m_pWindow->subscribeEvent ( CEGUI::Editbox::EventTextAccepted, Callback );
}
