/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUITab.cpp
*  PURPOSE:     Page of a tab panel
*
*****************************************************************************/

#include "StdInc.h"


CGUITab::CGUITab ( CGUI* pGUI, CGUIElement* pParent, const char* szCaption )
{
    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = pGUI->GetWindowManager ()->createWindow ( "DefaultWindow", szUnique );
    m_pWindow->setDestroyedByParent ( true );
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


CGUITab::~CGUITab ( void )
{
    m_pWindow->destroy ();
}
