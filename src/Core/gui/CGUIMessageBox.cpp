/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIMessageBox.cpp
*  PURPOSE:     Message box
*
*****************************************************************************/

#include "StdInc.h"
#include "CFilePathTranslator.h"


CGUIMessageBox::CGUIMessageBox ( CGUI* pGUI, const char* szTitle, const char* szCaption, unsigned int uiFlags, GUI_CALLBACK* pResponseHandler, CGUIElement* pParent )
{
    CFilePathTranslator FileTranslator;
    std::string WorkingDirectory;
    char szCurrentDirectory [ 1024 ];

    // The icons are relative to the MTA directory
    FileTranslator.SetCurrentWorkingDirectory ( "MTA" );
    FileTranslator.GetCurrentWorkingDirectory ( WorkingDirectory );
    GetCurrentDirectory ( sizeof ( szCurrentDirectory ), szCurrentDirectory );
    SetCurrentDirectory ( WorkingDirectory.c_str () );

    m_bAutoDestroy = true;
    m_pIcon = NULL;
    m_pButton = NULL;
    m_pCaption = NULL;

    // Create window
    m_pWindow = pGUI->CreateWnd ( pParent, szTitle );
    m_pWindow->SetAlwaysOnTop ( true );
    m_pWindow->SetCloseButtonEnabled ( false );
    m_pWindow->SetPosition ( 0.325f, 0.4125f );
    m_pWindow->SetSizingEnabled ( false );
    m_pWindow->SetSize ( 0.35f, 0.225f );

    // Create the icon
    m_pIcon = pGUI->CreateStaticImage ( m_pWindow );
    m_pIcon->SetFrameEnabled ( false );
    m_pIcon->SetPosition ( 0.05f, 0.20f );
    m_pIcon->SetSize ( 0.15f, 0.30f );

    if ( uiFlags & MB_ICON_INFO )
        m_pIcon->LoadFromFile ( "datafiles\\imagesets\\info.tga" );
    else if ( uiFlags & MB_ICON_QUESTION )
        m_pIcon->LoadFromFile ( "datafiles\\imagesets\\question.tga" );
    else if ( uiFlags & MB_ICON_WARNING )
        m_pIcon->LoadFromFile ( "datafiles\\imagesets\\warning.tga" );
    else if ( uiFlags & MB_ICON_ERROR )
        m_pIcon->LoadFromFile ( "datafiles\\imagesets\\error.tga" );

    // Create caption label
    m_pCaption = pGUI->CreateLabel ( m_pWindow, szCaption );
    m_pCaption->SetPosition ( 0.27f, 0.10f );
    m_pCaption->SetSize ( 0.68f, 0.64f );
    m_pCaption->SetHorizontalAlign ( CGUI_ALIGN_LEFT_WORDWRAP );
    m_pCaption->SetVerticalAlign ( CGUI_ALIGN_VERTICALCENTER );

    // Create buttons
    if ( uiFlags & MB_BUTTON_OK )
        m_pButton = pGUI->CreateButton ( m_pWindow, "OK" );
    else if ( uiFlags & MB_BUTTON_CANCEL )
        m_pButton = pGUI->CreateButton ( m_pWindow, "Cancel" );
    else if ( uiFlags & MB_BUTTON_YES )
        m_pButton = pGUI->CreateButton ( m_pWindow, "Yes" );

    if ( m_pButton )
    {
        m_pButton->SetPosition ( 0.35f, 0.76f );
        m_pButton->SetSize ( 0.30f, 0.18f );

        if ( pResponseHandler )
            m_pButton->SetClickHandler ( *pResponseHandler );

        m_pButton->SetClickHandler ( GUI_CALLBACK ( &CGUIMessageBox::Event_OnClick, this ) );
    }

    m_pWindow->SetKeyDownHandler ( GUI_CALLBACK ( &CGUIMessageBox::Event_OnKeyDown, this ) );

    SetCurrentDirectory ( szCurrentDirectory );

    // And finally set the focus to our window
    m_pWindow->Activate ();
}


CGUIMessageBox::~CGUIMessageBox ( void )
{
    if ( m_pButton )
        delete m_pButton;

    if ( m_pCaption )
        delete m_pCaption;

    if ( m_pIcon )
        delete m_pIcon;

    if ( m_pWindow )
        delete m_pWindow;
}


void CGUIMessageBox::SetAutoDestroy ( bool bAutoDestroy )
{
    m_bAutoDestroy = bAutoDestroy;
}


bool CGUIMessageBox::Event_OnKeyDown ( const CEGUI::EventArgs& Args )
{
    // The return key is the same as a click on the button
    if ( reinterpret_cast < const CEGUI::KeyEventArgs& > ( Args ).scancode == CEGUI::Key::Return )
    {
        if ( m_pButton )
            m_pButton->Click ();
    }

    return true;
}


bool CGUIMessageBox::Event_OnClick ( const CEGUI::EventArgs& Args )
{
    m_pWindow->SetVisible ( false );

    if ( m_bAutoDestroy )
        delete this;

    return true;
}
