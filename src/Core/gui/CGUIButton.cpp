/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIButton.cpp
*  PURPOSE:     Button
*
*****************************************************************************/

#include "StdInc.h"


CGUIButton::CGUIButton ( CGUI* pGUI, CGUIElement* pParent, const char* szCaption )
{
    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = pGUI->GetWindowManager ()->createWindow ( "SharpHour/Button", szUnique );
    m_pWindow->setDestroyedByParent ( false );
    m_pWindow->setRect ( CEGUI::Relative, CEGUI::Rect ( 0.10f, 0.10f, 0.30f, 0.20f ) );
    m_pWindow->setText ( szCaption );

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


CGUIButton::~CGUIButton ( void )
{
    m_pWindow->destroy ();
}


void CGUIButton::Click ( void )
{
    CEGUI::EventArgs Args;
    Args.handled = false;
    m_pWindow->fireEvent ( CEGUI::PushButton::EventClicked, Args );
}


void CGUIButton::SetClickHandler ( GUI_CALLBACK Callback )
{
    m_pWindow->subscribeEvent ( CEGUI::PushButton::EventClicked, Callback );
}
