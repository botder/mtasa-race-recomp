/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CQuickConnect.cpp
*  PURPOSE:     Quick connect window
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

using std::string;

CQuickConnect::CQuickConnect ( CGUI* pManager, CMainMenu* pMainMenu )
{
    m_pMainMenu = pMainMenu;
    m_pManager = pManager;

    // Create our window
    m_pWindow = pManager->CreateWnd ( NULL, "Quick Connect" );
    m_pWindow->SetCloseButtonEnabled ( false );
    m_pWindow->SetMovable ( false );
    m_pWindow->SetPosition ( 0.35f, 0.375f );
    m_pWindow->SetSize ( 0.35f, 0.2f );
    m_pWindow->SetSizingEnabled ( false );

    // Create the host controls
    m_pLabelHost = pManager->CreateLabel ( m_pWindow, "Host:" );
    m_pLabelHost->SetPosition ( 0.028f, 0.25f );

    m_pEditHost = pManager->CreateEdit ( m_pWindow );
    m_pEditHost->SetPosition ( 0.17f, 0.2f );
    m_pEditHost->SetSize ( 0.55f, 0.2f );
    m_pEditHost->SetMaxLength ( 128 );

    // Create the port controls
    m_pLabelColon = pManager->CreateLabel ( m_pWindow, ":" );
    m_pLabelColon->SetPosition ( 0.725f, 0.25f );

    m_pEditPort = pManager->CreateEdit ( m_pWindow );
    m_pEditPort->SetPosition ( 0.75f, 0.2f );
    m_pEditPort->SetSize ( 0.21f, 0.2f );
    m_pEditPort->SetMaxLength ( 5 );

    // Create the password controls
    m_pLabelPassword = pManager->CreateLabel ( m_pWindow, "Pass:" );
    m_pLabelPassword->SetPosition ( 0.028f, 0.49f );

    m_pEditPassword = pManager->CreateEdit ( m_pWindow );
    m_pEditPassword->SetPosition ( 0.17f, 0.44f );
    m_pEditPassword->SetSize ( 0.79f, 0.2f );
    m_pEditPassword->SetMasked ( true );

    // Create the buttons
    m_pButtonConnect = pManager->CreateButton ( m_pWindow, "Connect" );
    m_pButtonConnect->SetPosition ( 0.04f, 0.71f );
    m_pButtonConnect->SetSize ( 0.4f, 0.2f );

    m_pButtonBack = pManager->CreateButton ( m_pWindow, "Back" );
    m_pButtonBack->SetPosition ( 0.56f, 0.71f );
    m_pButtonBack->SetSize ( 0.4f, 0.2f );

    // Set the event handlers
    m_pButtonConnect->SetClickHandler ( GUI_CALLBACK ( &CQuickConnect::OnConnectButtonClick, this ) );
    m_pButtonBack->SetClickHandler ( GUI_CALLBACK ( &CQuickConnect::OnBackButtonClick, this ) );
}


CQuickConnect::~CQuickConnect ( void )
{
    // Delete the controls
    if ( m_pButtonBack )
        delete m_pButtonBack;
    if ( m_pButtonConnect )
        delete m_pButtonConnect;
    if ( m_pEditPort )
        delete m_pEditPort;
    if ( m_pLabelColon )
        delete m_pLabelColon;
    if ( m_pEditHost )
        delete m_pEditHost;
    if ( m_pLabelHost )
        delete m_pLabelHost;
    if ( m_pEditPassword )
        delete m_pEditPassword;
    if ( m_pLabelPassword )
        delete m_pLabelPassword;

    // Delete the window
    if ( m_pWindow )
        delete m_pWindow;
}


void CQuickConnect::SetVisible ( bool bVisible )
{
    m_pWindow->SetVisible ( bVisible );

    if ( bVisible )
    {
        m_pMainMenu->SetSubmenuOpen ( true );
        m_pWindow->Activate ();

        // Load the latest settings
        LoadSettings ();
    }
    else
    {
        m_pMainMenu->SetSubmenuOpen ( false );

        // Store the settings
        SaveSettings ();
    }
}


bool CQuickConnect::OnBackButtonClick ( const CEGUI::EventArgs& Args )
{
    // Close and save the settings
    m_pWindow->SetVisible ( false );
    m_pMainMenu->SetSubmenuOpen ( false );
    SaveSettings ();
    return true;
}


bool CQuickConnect::OnConnectButtonClick ( const CEGUI::EventArgs& Args )
{
    // No host specified?
    if ( m_pEditHost->GetText ().length () == 0 )
    {
        new CGUIMessageBox ( m_pManager, "Error", "No host specified!", MB_BUTTON_OK | MB_ICON_INFO );
        return false;
    }

    // No port specified?
    if ( m_pEditPort->GetText ().length () == 0 )
    {
        new CGUIMessageBox ( m_pManager, "Error", "No port specified!", MB_BUTTON_OK | MB_ICON_INFO );
        return false;
    }

    // Valid port?
    if ( atoi ( m_pEditPort->GetText ().c_str () ) == 0 )
    {
        new CGUIMessageBox ( m_pManager, "Error", "Invalid port specified!", MB_BUTTON_OK | MB_ICON_INFO );
        return false;
    }

    // Get the nickname
    CConfig Config ( GetMtaPath ( "blue.conf" ).c_str () );
    char szNick [256];
    if ( !Config.GetValue ( "Nick", szNick, 1 ) || strlen ( szNick ) == 0 )
    {
        strcpy ( szNick, "Player" );
    }

    // Valid nickname?
    if ( !CCore::GetSingleton ().IsValidNick ( szNick ) )
    {
        new CGUIMessageBox ( m_pManager, "Error", "Invalid nickname! Please go to Settings and set a new!", MB_BUTTON_OK | MB_ICON_INFO );
        return false;
    }

    // Assemble the arguments to pass
    string strArguments ( szNick );
    strArguments += " ";
    strArguments += m_pEditHost->GetText ().c_str ();
    strArguments += " ";
    strArguments += m_pEditPort->GetText ().c_str ();
    strArguments += " ";
    strArguments += m_pEditPassword->GetText ().c_str ();

    // Start the mod
    if ( !CModManager::GetSingleton ().Load ( "race", strArguments.c_str () ) )
    {
        new CGUIMessageBox ( m_pManager, "Error", "Could not load 'race' mod!", MB_BUTTON_OK | MB_ICON_INFO );
    }
    else
    {
        // Close and save the settings
        m_pWindow->SetVisible ( false );
        m_pMainMenu->SetSubmenuOpen ( false );
        SaveSettings ();
    }

    return true;
}


void CQuickConnect::LoadSettings ( void )
{
    CConfig Config ( GetMtaPath ( "blue.conf" ).c_str () );
    char szValue [256];

    // Host
    if ( !Config.GetValue ( "LastHost", szValue, 1 ) )
        szValue [0] = 0;
    m_pEditHost->SetText ( szValue );

    // Port
    if ( !Config.GetValue ( "LastPort", szValue, 1 ) )
        strcpy ( szValue, "22003" );
    m_pEditPort->SetText ( szValue );

    // Password
    m_pEditPassword->SetText ( "" );
}


void CQuickConnect::SaveSettings ( void )
{
    char szNick [256];

    // Keep the nickname
    {
        CConfig Config ( GetMtaPath ( "blue.conf" ).c_str () );
        if ( !Config.GetValue ( "Nick", szNick, 1 ) )
            szNick [0] = 0;
    }

    FILE* pFile = fopen ( GetMtaPath ( "blue.conf" ).c_str (), "w+" );
    if ( pFile )
    {
        const char* szPort = m_pEditPort->GetText ().c_str ();
        const CEGUI::String& strHost = m_pEditHost->GetText ();
        fprintf ( pFile, "Nick %s\nLastHost %s\nLastPort %s", szNick, strHost.c_str (), szPort );
        fclose ( pFile );
    }
}
