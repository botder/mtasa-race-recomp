/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CSettings.cpp
*  PURPOSE:     Settings window
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

CSettings::CSettings ( CGUI* pManager, CMainMenu* pMainMenu )
{
    m_pManager = pManager;
    m_pMainMenu = pMainMenu;

    // Init our window
    m_pWindow = pManager->CreateWnd ( NULL, "Settings" );
    m_pWindow->SetCloseButtonEnabled ( false );
    m_pWindow->SetMovable ( false );
    m_pWindow->SetPosition ( 0.15f, 0.2f );
    m_pWindow->SetSize ( 0.7f, 0.6f );
    m_pWindow->SetSizingEnabled ( false );
    m_pWindow->SetVisible ( false );

    // Create the tab panel and necessary tabs
    m_pTabs = pManager->CreateTabPanel ( m_pWindow );
    m_pTabs->SetPosition ( 0, 0.065f );
    m_pTabs->SetSize ( 1.0f, 0.85f );
    CGUITab* pTabMultiplayer = m_pTabs->CreateTab ( "Multiplayer " );

    // Create buttons
    m_pButtonOK = pManager->CreateButton ( m_pWindow, "OK" );
    m_pButtonOK->SetPosition ( 0.5f, 0.92f );
    m_pButtonOK->SetSize ( 0.23f, 0.07f );
    m_pButtonOK->SetVisible ( true );

    m_pButtonCancel = pManager->CreateButton ( m_pWindow, "Cancel" );
    m_pButtonCancel->SetPosition ( 0.78f, 0.92f );
    m_pButtonCancel->SetSize ( 0.23f, 0.07f );
    m_pButtonCancel->SetVisible ( true );

    // Create the nickname controls
    m_pLabelNick = pManager->CreateLabel ( pTabMultiplayer, "Nick:" );
    m_pLabelNick->SetPosition ( 0.022f, 0.083f );
    m_pLabelNick->SetSize ( 0.4f, 0.3f );

    m_pEditNick = pManager->CreateEdit ( pTabMultiplayer );
    m_pEditNick->SetPosition ( 0.1f, 0.08f );
    m_pEditNick->SetSize ( 0.3f, 0.08f );
    m_pEditNick->SetMaxLength ( 16 );

    // Set up the events
    m_pButtonOK->SetClickHandler ( GUI_CALLBACK ( &CSettings::OnOKButtonClick, this ) );
    m_pButtonCancel->SetClickHandler ( GUI_CALLBACK ( &CSettings::OnCancelButtonClick, this ) );
}


CSettings::~CSettings ( void )
{
    if ( m_pButtonCancel )
        delete m_pButtonCancel;
    if ( m_pButtonOK )
        delete m_pButtonOK;
    if ( m_pWindow )
        delete m_pWindow;
}


void CSettings::SetVisible ( bool bVisible )
{
    m_pWindow->SetVisible ( bVisible );

    if ( bVisible )
    {
        m_pWindow->Activate ();

        // Load the settings
        LoadNick ();
    }
}


void CSettings::LoadNick ( void )
{
    CConfig Config ( GetMtaPath ( "blue.conf" ).c_str () );
    char szNick [256];
    if ( !Config.GetValue ( "Nick", szNick, 1 ) || strlen ( szNick ) == 0 )
    {
        strcpy ( szNick, "Player" );
    }

    m_pEditNick->SetText ( szNick );
}


void CSettings::SaveNick ( void )
{
    char szHost [256];
    char szPort [256];

    // Keep the other values of the file
    CConfig* pConfig = new CConfig ( GetMtaPath ( "blue.conf" ).c_str () );
    if ( !pConfig->GetValue ( "LastHost", szHost, 1 ) )
        szHost [0] = 0;
    if ( !pConfig->GetValue ( "LastPort", szPort, 1 ) )
        szPort [0] = 0;
    delete pConfig;

    FILE* pFile = fopen ( GetMtaPath ( "blue.conf" ).c_str (), "w+" );
    if ( pFile )
    {
        const CEGUI::String& strNick = m_pEditNick->GetText ();
        fprintf ( pFile, "Nick %s\nLastHost %s\nLastPort %s\n", strNick.c_str (), szHost, szPort );
        fclose ( pFile );
    }

    // Tell the mod about it
    CCore::GetSingleton ().GetCommands ()->Execute ( "nick", m_pEditNick->GetText ().c_str () );
}


bool CSettings::OnOKButtonClick ( const CEGUI::EventArgs& Args )
{
    // Valid nickname?
    const char* szNick = m_pEditNick->GetText ().c_str ();
    if ( !CCore::GetSingleton ().IsValidNick ( szNick ) )
    {
        new CGUIMessageBox ( m_pManager, "Error", "Your nickname contains invalid characters!", MB_BUTTON_OK | MB_ICON_INFO );
        return true;
    }

    // Save it and close the window
    SaveNick ();
    m_pWindow->SetVisible ( false );
    m_pMainMenu->SetSubmenuOpen ( false );
    return true;
}


bool CSettings::OnCancelButtonClick ( const CEGUI::EventArgs& Args )
{
    // Close the window
    m_pWindow->SetVisible ( false );
    m_pMainMenu->SetSubmenuOpen ( false );
    return true;
}
