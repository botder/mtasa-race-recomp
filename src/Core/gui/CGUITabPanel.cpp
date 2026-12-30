/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUITabPanel.cpp
*  PURPOSE:     Tab panel
*
*****************************************************************************/

#include "StdInc.h"


CGUITabPanel::CGUITabPanel ( CGUI* pGUI, CGUIElement* pParent )
{
    m_pGUI = pGUI;
    memset ( m_pTabs, 0, sizeof ( m_pTabs ) );

    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    m_pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = m_pGUI->GetWindowManager ()->createWindow ( "SharpHour/TabControl", szUnique );
    m_pWindow->setDestroyedByParent ( false );
    m_pWindow->setRect ( CEGUI::Relative, CEGUI::Rect ( 0.90f, 0.90f, 0.90f, 0.90f ) );

    // If a parent is specified, add it to its children list, if not, add it as a child to the root window
    if ( pParent )
    {
        SetParent ( pParent );
    }
    else
    {
        m_pGUI->AddChild ( this );
    }
}


CGUITabPanel::~CGUITabPanel ( void )
{
    m_pWindow->destroy ();
}


CGUITab* CGUITabPanel::CreateTab ( const char* szCaption )
{
    // Use the first free slot
    for ( unsigned int i = 0; i < CGUI_MAX_TABS; i++ )
    {
        if ( !m_pTabs [ i ] )
        {
            m_pTabs [ i ] = new CGUITab ( m_pGUI, this, szCaption );
            return m_pTabs [ i ];
        }
    }

    return NULL;
}
