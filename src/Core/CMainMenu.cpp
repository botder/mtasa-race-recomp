/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CMainMenu.cpp
*  PURPOSE:     Main menu
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"


CSettings* CMainMenu::GetSettings ( void )
{
    return m_pSettings;
}


bool CMainMenu::IsVisible ( void )
{
    return m_bIsVisible;
}


void CMainMenu::SetIsIngame ( bool bIsIngame )
{
    // Save some performance by making sure we don't do all this if the new state == old state
    if ( m_bIsIngame != bIsIngame )
    {
        m_bIsIngame = bIsIngame;

        m_pQuickConnectButton->SetVisible ( !bIsIngame );
        m_pBrowseServersButton->SetVisible ( !bIsIngame );
        m_pResumeButton->SetVisible ( bIsIngame );
        m_pDisconnectButton->SetVisible ( bIsIngame );
        m_pSettingsButton->SetVisible ( true );
        m_pQuitButton->SetVisible ( true );
        m_pAboutButton->SetVisible ( true );
        m_pMapEditorButton->SetVisible ( true );

        if ( bIsIngame )
            m_pWindow->SetPosition ( 0.4f, 0.35f );
        else
            m_pWindow->SetPosition ( 0.02f, 0.63f );
    }
}


bool CMainMenu::GetIsIngame ( void )
{
    return m_bIsIngame;
}


void CMainMenu::SetServerBrowserVisible ( bool bVisible )
{
    m_pServerBrowser->SetVisible ( bVisible );
    m_bSubmenuOpen = bVisible;
}


bool CMainMenu::OnQuickConnectButtonClick ( const CEGUI::EventArgs& Args )
{
    if ( !m_bSubmenuOpen )
    {
        m_pQuickConnect->SetVisible ( true );
        m_bSubmenuOpen = true;
        m_pWindow->SetVisible ( false );
    }
    return true;
}


bool CMainMenu::OnBrowseServersButtonClick ( const CEGUI::EventArgs& Args )
{
    if ( !m_bSubmenuOpen )
    {
        m_pServerBrowser->SetVisible ( true );
        m_bSubmenuOpen = true;
        m_pWindow->SetVisible ( false );
    }
    return true;
}


bool CMainMenu::OnSettingsButtonClick ( const CEGUI::EventArgs& Args )
{
    if ( !m_bSubmenuOpen )
    {
        m_pSettings->SetVisible ( true );
        m_bSubmenuOpen = true;
        m_pWindow->SetVisible ( false );
    }
    return true;
}


bool CMainMenu::OnAboutButtonClick ( const CEGUI::EventArgs& Args )
{
    if ( !m_bSubmenuOpen )
    {
        m_pCredits->SetVisible ( true );
        m_bSubmenuOpen = true;
        m_pWindow->SetVisible ( false );
    }
    return true;
}


CMainMenu::~CMainMenu ( void )
{
    // Destroy the submenus
    if ( m_pCredits )
        delete m_pCredits;
    if ( m_pSettings )
        delete m_pSettings;
    if ( m_pServerBrowser )
        delete m_pServerBrowser;
    if ( m_pQuickConnect )
        delete m_pQuickConnect;

    // Destroy the controls
    if ( m_pQuitButton )
        delete m_pQuitButton;
    if ( m_pSettingsButton )
        delete m_pSettingsButton;
    if ( m_pAboutButton )
        delete m_pAboutButton;
    if ( m_pDisconnectButton )
        delete m_pDisconnectButton;
    if ( m_pBrowseServersButton )
        delete m_pBrowseServersButton;
    if ( m_pResumeButton )
        delete m_pResumeButton;
    if ( m_pQuickConnectButton )
        delete m_pQuickConnectButton;
    if ( m_pWindow )
        delete m_pWindow;
    if ( m_pBackground )
        delete m_pBackground;
}


void CMainMenu::Update ( void )
{
    // Get the game interface and the system state
    eSystemState SystemState = CCore::GetSingleton ().GetGame ()->GetSystemState ();

    // Update the credits
    m_pCredits->Update ();

    // Force the mainmenu on if we're at GTA's mainmenu or not ingame
    if ( ( SystemState == GS_FRONTEND || SystemState == GS_PLAYING_GAME ) && !m_bIsIngame )
    {
        // Cope with early finish
        static short sWaitForMenu = 0;
        if ( sWaitForMenu >= 250 )
            m_bIsVisible = true;
        else
            sWaitForMenu++;
    }

    // If we're visible
    if ( m_bIsVisible && SystemState != GS_INIT_PLAYING_GAME )
    {
        // If we're at the game's mainmenu, or ingame when m_bIsIngame is false, show the background
        if ( SystemState != GS_FRONTEND && ( SystemState != GS_PLAYING_GAME || m_bIsIngame ) )
            m_pBackground->SetVisible ( false );
        else
            m_pBackground->SetVisible ( true );

        // Hide the window while a submenu is open
        if ( m_bSubmenuOpen )
            m_pWindow->SetVisible ( false );
        else
            m_pWindow->SetVisible ( true );
    }
    else
    {
        // Keep the background for one more frame while the game loads
        static bool bLoadingFrame = false;
        if ( SystemState == GS_INIT_PLAYING_GAME && !bLoadingFrame )
        {
            bLoadingFrame = true;
            m_pWindow->SetVisible ( false );
            m_pBackground->SetVisible ( true );
        }
        else
        {
            m_pWindow->SetVisible ( false );
            m_pBackground->SetVisible ( false );
        }
    }

    // Update the server browser
    m_pServerBrowser->Update ();
}


void CMainMenu::SetVisible ( bool bVisible )
{
    CCore::GetSingleton ().GetMultiplayer ()->DisablePadHandler ( bVisible );

    m_bIsVisible = bVisible;

    // If we're hiding, hide any submenu we might've had
    if ( !bVisible )
    {
        m_pQuickConnect->SetVisible ( false );
        m_pServerBrowser->SetVisible ( false );
        m_pSettings->SetVisible ( false );
        m_pCredits->SetVisible ( false );
        m_bSubmenuOpen = false;
    }
}


bool CMainMenu::OnResumeButtonClick ( const CEGUI::EventArgs& Args )
{
    SetVisible ( false );
    return true;
}


bool CMainMenu::OnDisconnectButtonClick ( const CEGUI::EventArgs& Args )
{
    // Send "disconnect" command to the command handler
    CCommands::GetSingleton ().Execute ( "disconnect", "" );
    return true;
}


bool CMainMenu::OnMapEditorButtonClick ( const CEGUI::EventArgs& Args )
{
    // Load the map editor
    if ( CModManager::GetSingleton ().Load ( "map_editor", "" ) )
    {
        SetVisible ( false );
    }
    else
    {
        new CGUIMessageBox ( m_pManager, "Error", "Could not load the race creator!", MB_BUTTON_OK | MB_ICON_INFO );
    }
    return true;
}


bool CMainMenu::OnQuitButtonClick ( const CEGUI::EventArgs& Args )
{
    // Send "exit" command to the command handler
    CCommands::GetSingleton ().Execute ( "exit", "" );
    return true;
}


CMainMenu::CMainMenu ( CGUI* pManager )
{
    m_pManager = pManager;
    m_bIsVisible = false;
    m_bIsIngame = true;
    m_bSubmenuOpen = false;

    // Create the background image
    m_pBackground = pManager->CreateStaticImage ();
    m_pBackground->LoadFromFile ( "datafiles\\imagesets\\background.png" );
    m_pBackground->MoveToBack ();
    m_pBackground->SetFrameEnabled ( false );
    m_pBackground->SetVisible ( false );
    m_pBackground->SetZOrderingEnabled ( false );

    // Create the window
    m_pWindow = pManager->CreateWnd ( NULL, "Multi Theft Auto" );
    m_pWindow->SetCloseButtonEnabled ( false );
    m_pWindow->SetMovable ( false );
    m_pWindow->SetPosition ( 0.02f, 0.63f );
    m_pWindow->SetSize ( 0.2f, 0.35f );
    m_pWindow->SetSizingEnabled ( false );
    m_pWindow->SetVisible ( false );

    // Create the buttons
    m_pQuickConnectButton = pManager->CreateButton ( m_pWindow, "Quick connect" );
    m_pQuickConnectButton->SetPosition ( 0.05f, 0.12f );
    m_pQuickConnectButton->SetSize ( 0.9f, 0.12166667f );
    m_pQuickConnectButton->SetVisible ( false );

    m_pResumeButton = pManager->CreateButton ( m_pWindow, "Resume" );
    m_pResumeButton->SetPosition ( 0.05f, 0.12f );
    m_pResumeButton->SetSize ( 0.9f, 0.12166667f );
    m_pResumeButton->SetVisible ( false );

    m_pBrowseServersButton = pManager->CreateButton ( m_pWindow, "Browse servers" );
    m_pBrowseServersButton->SetPosition ( 0.05f, 0.26166667f );
    m_pBrowseServersButton->SetSize ( 0.9f, 0.12166667f );
    m_pBrowseServersButton->SetVisible ( false );

    m_pDisconnectButton = pManager->CreateButton ( m_pWindow, "Disconnect" );
    m_pDisconnectButton->SetPosition ( 0.05f, 0.26166667f );
    m_pDisconnectButton->SetSize ( 0.9f, 0.12166667f );
    m_pDisconnectButton->SetVisible ( false );

    m_pMapEditorButton = pManager->CreateButton ( m_pWindow, "Map editor" );
    m_pMapEditorButton->SetPosition ( 0.05f, 0.40333333f );
    m_pMapEditorButton->SetSize ( 0.9f, 0.12166667f );
    m_pMapEditorButton->SetVisible ( false );

    m_pSettingsButton = pManager->CreateButton ( m_pWindow, "Settings" );
    m_pSettingsButton->SetPosition ( 0.05f, 0.545f );
    m_pSettingsButton->SetSize ( 0.9f, 0.12166667f );
    m_pSettingsButton->SetVisible ( false );

    m_pAboutButton = pManager->CreateButton ( m_pWindow, "About" );
    m_pAboutButton->SetPosition ( 0.05f, 0.68666667f );
    m_pAboutButton->SetSize ( 0.9f, 0.12166667f );
    m_pAboutButton->SetVisible ( false );

    m_pQuitButton = pManager->CreateButton ( m_pWindow, "Quit" );
    m_pQuitButton->SetPosition ( 0.05f, 0.82833333f );
    m_pQuitButton->SetSize ( 0.9f, 0.12166667f );
    m_pQuitButton->SetVisible ( false );

    // Create the submenus
    m_pQuickConnect = new CQuickConnect ( pManager, this );
    m_pQuickConnect->SetVisible ( false );

    m_pServerBrowser = new CServerBrowser ( pManager, this );
    m_pServerBrowser->SetVisible ( false );

    m_pSettings = new CSettings ( pManager, this );
    m_pSettings->SetVisible ( false );

    m_pCredits = new CCredits ( m_pManager, this );
    m_pCredits->SetVisible ( false );

    // Set up the events
    m_pQuickConnectButton->SetClickHandler ( GUI_CALLBACK ( &CMainMenu::OnQuickConnectButtonClick, this ) );
    m_pResumeButton->SetClickHandler ( GUI_CALLBACK ( &CMainMenu::OnResumeButtonClick, this ) );
    m_pBrowseServersButton->SetClickHandler ( GUI_CALLBACK ( &CMainMenu::OnBrowseServersButtonClick, this ) );
    m_pDisconnectButton->SetClickHandler ( GUI_CALLBACK ( &CMainMenu::OnDisconnectButtonClick, this ) );
    m_pMapEditorButton->SetClickHandler ( GUI_CALLBACK ( &CMainMenu::OnMapEditorButtonClick, this ) );
    m_pSettingsButton->SetClickHandler ( GUI_CALLBACK ( &CMainMenu::OnSettingsButtonClick, this ) );
    m_pAboutButton->SetClickHandler ( GUI_CALLBACK ( &CMainMenu::OnAboutButtonClick, this ) );
    m_pQuitButton->SetClickHandler ( GUI_CALLBACK ( &CMainMenu::OnQuitButtonClick, this ) );

    // We're not ingame
    SetIsIngame ( false );
}
