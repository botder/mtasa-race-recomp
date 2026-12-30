/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIWindow.cpp
*  PURPOSE:     Frame window
*
*****************************************************************************/

#include "StdInc.h"


CGUIWindow::CGUIWindow ( CGUI* pGUI, CGUIElement* pParent, const char* szCaption )
{
    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = pGUI->GetWindowManager ()->createWindow ( "SharpHour/FrameWindow", szUnique );
    m_pWindow->setDestroyedByParent ( false );
    m_pWindow->setRect ( CEGUI::Relative, CEGUI::Rect ( 0.10f, 0.10f, 0.60f, 0.90f ) );
    m_pWindow->setText ( szCaption );
    reinterpret_cast < CEGUI::FrameWindow* > ( m_pWindow )->setRollupEnabled ( false );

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


CGUIWindow::~CGUIWindow ( void )
{
    m_pWindow->destroy ();
}


void CGUIWindow::SetMovable ( bool bMovable )
{
    reinterpret_cast < CEGUI::FrameWindow* > ( m_pWindow )->setDragMovingEnabled ( bMovable );
}


void CGUIWindow::SetSizingEnabled ( bool bSizingEnabled )
{
    reinterpret_cast < CEGUI::FrameWindow* > ( m_pWindow )->setSizingEnabled ( bSizingEnabled );
}


void CGUIWindow::SetCloseButtonEnabled ( bool bCloseButtonEnabled )
{
    reinterpret_cast < CEGUI::FrameWindow* > ( m_pWindow )->setCloseButtonEnabled ( bCloseButtonEnabled );
}


void CGUIWindow::SetCloseClickHandler ( GUI_CALLBACK Callback )
{
    m_pWindow->subscribeEvent ( CEGUI::FrameWindow::EventCloseClicked, Callback );
}


void CGUIWindow::SetKeyDownHandler ( GUI_CALLBACK Callback )
{
    m_pWindow->subscribeEvent ( CEGUI::Window::EventKeyDown, Callback );
}
