/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUILabel.cpp
*  PURPOSE:     Static text
*
*****************************************************************************/

#include "StdInc.h"


CGUILabel::CGUILabel ( CGUI* pGUI, CGUIElement* pParent, const char* szText )
{
    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = pGUI->GetWindowManager ()->createWindow ( "SharpHour/StaticText", szUnique );
    m_pWindow->setDestroyedByParent ( false );
    m_pWindow->moveToBack ();
    m_pWindow->disable ();
    m_pWindow->setZOrderingEnabled ( false );

    reinterpret_cast < CEGUI::StaticText* > ( m_pWindow )->setFrameEnabled ( false );
    SetHorizontalAlign ( CGUI_ALIGN_LEFT );
    SetVerticalAlign ( CGUI_ALIGN_TOP );
    SetText ( szText );
    reinterpret_cast < CEGUI::StaticText* > ( m_pWindow )->setBackgroundEnabled ( false );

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


CGUILabel::~CGUILabel ( void )
{
    m_pWindow->destroy ();
}


void CGUILabel::SetText ( CEGUI::String Text )
{
    // Set the new text and size the text field after it
    m_pWindow->setText ( Text );
    m_pWindow->setSize ( CEGUI::Absolute, CEGUI::Size ( m_pWindow->getFont ()->getTextExtent ( Text ), m_pWindow->getFont ()->getFontHeight () ) );
}


void CGUILabel::SetVerticalAlign ( CGUIVerticalAlign eAlign )
{
    reinterpret_cast < CEGUI::StaticText* > ( m_pWindow )->setVerticalFormatting ( static_cast < CEGUI::StaticText::VertFormatting > ( eAlign ) );
}


void CGUILabel::SetHorizontalAlign ( CGUIHorizontalAlign eAlign )
{
    reinterpret_cast < CEGUI::StaticText* > ( m_pWindow )->setHorizontalFormatting ( static_cast < CEGUI::StaticText::HorzFormatting > ( eAlign ) );
}


void CGUILabel::SetTextColor ( CGUIColor Color )
{
    reinterpret_cast < CEGUI::StaticText* > ( m_pWindow )->setTextColours ( CEGUI::colour ( 1.0f / 255.0f * Color.R, 1.0f / 255.0f * Color.G, 1.0f / 255.0f * Color.B ) );
}


void CGUILabel::SetTextColor ( int iRed, int iGreen, int iBlue )
{
    reinterpret_cast < CEGUI::StaticText* > ( m_pWindow )->setTextColours ( CEGUI::colour ( 1.0f / 255.0f * iRed, 1.0f / 255.0f * iGreen, 1.0f / 255.0f * iBlue ) );
}
