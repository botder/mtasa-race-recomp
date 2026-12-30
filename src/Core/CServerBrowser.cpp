/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CServerBrowser.cpp
*  PURPOSE:     Server browser window
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

template<> CServerBrowser * CSingleton < CServerBrowser >::m_pSingleton = NULL;

CServerBrowser::CServerBrowser ( CGUI* pManager, CMainMenu* pMainMenu )
{
    m_pManager = pManager;
    m_pMainMenu = pMainMenu;
    m_lLastUpdateTime = 0;
    m_bUpdate = false;

    // Create the window
    m_pWindow = pManager->CreateWnd ( NULL, "Server Browser" );
    m_pWindow->SetCloseButtonEnabled ( false );
    m_pWindow->SetMovable ( true );
    m_pWindow->SetSizingEnabled ( false );
    m_pWindow->SetPosition ( 0.05f, 0.0875f );
    m_pWindow->SetSize ( 0.9f, 0.825f );

    // Create the tab panel and necessary tabs
    m_pPanel = pManager->CreateTabPanel ( m_pWindow );
    m_pPanel->SetPosition ( 0, 0.05f );
    m_pPanel->SetSize ( 1.0f, 0.878f );
    CGUITab* pTab = m_pPanel->CreateTab ( "Server browser" );

    // Back button
    m_pBackButton = pManager->CreateButton ( m_pWindow, "Back" );
    m_pBackButton->SetPosition ( 0.83f, 0.935f );
    m_pBackButton->SetSize ( 0.15f, 0.04f );

    // Create the list and its columns
    m_pServerGrid = pManager->CreateGridList ( pTab );
    m_pServerGrid->SetPosition ( 0.02f, 0.05f );
    m_pServerGrid->SetSize ( 0.8f, 0.875f );
    m_hLocked = m_pServerGrid->AddColumn ( "", 0.03f );
    m_hName = m_pServerGrid->AddColumn ( "Name", 0.5f );
    m_hPlayers = m_pServerGrid->AddColumn ( "Players", 0.15f );
    m_hPing = m_pServerGrid->AddColumn ( "Ping", 0.15f );
    m_hHost = m_pServerGrid->AddColumn ( "Host", 0.25f );

    // Status label
    m_pStatusLabel = pManager->CreateLabel ( pTab, "Idle" );
    m_pStatusLabel->SetPosition ( 0.02f, 0.937f );
    m_pStatusLabel->SetSize ( 0.4f, 0.4f );
    m_pStatusLabel->SetMinimumSize ( 1.0f, 1.0f );
    m_pStatusLabel->SetMaximumSize ( 1.0f, 1.0f );

    // Connect button
    m_pConnectButton = pManager->CreateButton ( pTab, "Connect" );
    m_pConnectButton->SetPosition ( 0.83f, 0.05f );
    m_pConnectButton->SetSize ( 0.15f, 0.04f );

    // Refresh button
    m_pRefreshButton = pManager->CreateButton ( pTab, "Refresh" );
    m_pRefreshButton->SetPosition ( 0.83f, 0.11f );
    m_pRefreshButton->SetSize ( 0.15f, 0.04f );

    // Password controls
    m_pPasswordLabel = pManager->CreateLabel ( pTab, "Password:" );
    m_pPasswordLabel->SetPosition ( 0.83f, 0.17f );
    m_pPasswordLabel->SetMinimumSize ( 1.0f, 1.0f );
    m_pPasswordLabel->SetMaximumSize ( 1.0f, 1.0f );

    m_pPasswordEdit = pManager->CreateEdit ( pTab );
    m_pPasswordEdit->SetPosition ( 0.83f, 0.21f );
    m_pPasswordEdit->SetSize ( 0.15f, 0.055f );
    m_pPasswordEdit->SetMasked ( true );

    // Set up the events
    m_pServerGrid->SetDoubleClickHandler ( GUI_CALLBACK ( &CServerBrowser::OnServerDoubleClick, this ) );
    m_pConnectButton->SetClickHandler ( GUI_CALLBACK ( &CServerBrowser::OnConnectClick, this ) );
    m_pRefreshButton->SetClickHandler ( GUI_CALLBACK ( &CServerBrowser::OnRefreshClick, this ) );
    m_pBackButton->SetClickHandler ( GUI_CALLBACK ( &CServerBrowser::OnBackClick, this ) );

    // Create the locked icon
    m_pLockedIcon = new CGUIStaticImage ( pManager, m_pServerGrid );
    m_pLockedIcon->SetVisible ( false );
    m_pLockedIcon->SetFrameEnabled ( false );
    m_pLockedIcon->LoadFromFile ( "datafiles\\imagesets\\locked.tga" );

    // Create the list of servers
    m_pServerList = new CServerList;
}


CServerBrowser::~CServerBrowser ( void )
{
    if ( m_pServerList )
        delete m_pServerList;

    // Delete the controls
    if ( m_pPasswordLabel )
        delete m_pPasswordLabel;
    if ( m_pPasswordEdit )
        delete m_pPasswordEdit;
    if ( m_pConnectButton )
        delete m_pConnectButton;
    if ( m_pRefreshButton )
        delete m_pRefreshButton;
    if ( m_pBackButton )
        delete m_pBackButton;
    if ( m_pServerGrid )
        delete m_pServerGrid;

    // Delete the window
    if ( m_pWindow )
        delete m_pWindow;
}


void CServerBrowser::Update ( void )
{
    // Get the list when we get here for the first time
    static bool bFirstUpdate = true;
    if ( bFirstUpdate )
    {
        m_pServerList->Refresh ();
        bFirstUpdate = false;
    }

    // Did anything change?
    if ( m_pServerList->Pulse () )
    {
        m_bUpdate = true;
        m_pServerList->SetUpdated ( true );
    }

    // Update the list, once per second at most
    if ( m_bUpdate && m_pWindow->IsVisible () && m_lLastUpdateTime < clock () - 1000 )
    {
        UpdateServerList ();
        m_pStatusLabel->SetText ( m_pServerList->GetStatus () );
        m_lLastUpdateTime = clock ();
        m_bUpdate = false;
        m_pServerList->SetUpdated ( true );
    }
}


void CServerBrowser::SetVisible ( bool bVisible )
{
    m_pWindow->SetVisible ( bVisible );
}


void CServerBrowser::UpdateServerList ( void )
{
    bool bLocked = false;
    char szName [256];
    char szPing [256];
    char szPlayers [256];
    char szHost [256];

    // Add the servers that answered
    m_pServerGrid->Clear ();
    for ( int i = 0; i < m_pServerList->GetServerCount (); i++ )
    {
        int iRow = m_pServerGrid->AddRow ();
        m_pServerList->GetServerInfo ( iRow, szName, szHost, szPing, szPlayers, &bLocked );
        if ( strcmp ( szName, "<unscanned>" ) != 0 )
        {
            m_pServerGrid->SetItemText ( iRow, m_hName, szName );
            m_pServerGrid->SetItemText ( iRow, m_hPlayers, szPlayers, true );
            m_pServerGrid->SetItemText ( iRow, m_hPing, szPing, true );
            m_pServerGrid->SetItemText ( iRow, m_hHost, szHost, true );
            if ( bLocked )
            {
                m_pServerGrid->SetItemImage ( iRow, m_hLocked, m_pLockedIcon );
            }
        }
    }

    m_pServerList->SetUpdated ( true );
}


bool CServerBrowser::OnServerDoubleClick ( const CEGUI::EventArgs& Args )
{
    return OnConnectClick ( Args );
}


bool CServerBrowser::OnConnectClick ( const CEGUI::EventArgs& Args )
{
    // If any server is selected
    if ( m_pServerGrid->GetSelectedCount () > 0 )
    {
        char szArguments [256];
        char szHost [256];
        char szNick [256];
        char szPassword [48];
        char szPort [12];

        // Grab the address of the selected server
        int iRow = m_pServerGrid->GetSelectedItemRow ();
        CEGUI::String strAddress = m_pServerGrid->GetItemText ( iRow, m_hHost );

        // Split it up
        const char* szAddress = strAddress.c_str ();
        int iHostLength = strchr ( szAddress, ':' ) - strAddress.c_str ();
        if ( iHostLength < 0 || iHostLength > 255 )
        {
            new CGUIMessageBox ( m_pManager, "Error", "Internal error! (1)", MB_BUTTON_OK | MB_ICON_INFO );
        }
        else
        {
            strncpy ( szHost, strAddress.c_str (), iHostLength );
            szHost [iHostLength] = 0;

            int iPortLength = strlen ( strAddress.c_str () ) - iHostLength;
            if ( iPortLength < 0 || iPortLength > 12 )
            {
                new CGUIMessageBox ( m_pManager, "Error", "Internal error! (2)", MB_BUTTON_OK | MB_ICON_INFO );
            }
            else
            {
                strncpy ( szPort, strAddress.c_str () + iHostLength + 1, iPortLength );

                // Get the nickname
                {
                    CConfig Config ( GetMtaPath ( "blue.conf" ).c_str () );
                    if ( !Config.GetValue ( "Nick", szNick, 1 ) || strlen ( szNick ) == 0 )
                    {
                        strcpy ( szNick, "Player" );
                    }
                }

                // Valid nickname?
                if ( !CCore::GetSingleton ().IsValidNick ( szNick ) )
                {
                    new CGUIMessageBox ( m_pManager, "Error", "Invalid nickname! Please go to Settings and set a new!", MB_BUTTON_OK | MB_ICON_INFO );
                }
                else
                {
                    // Get the password
                    szPassword [47] = 0;
                    strncpy ( szPassword, m_pPasswordEdit->GetText ().c_str (), 47 );

                    // Start the mod
                    _snprintf ( szArguments, 256, "%s %s %s %s", szNick, szHost, szPort, szPassword );
                    if ( !CModManager::GetSingleton ().Load ( "race", szArguments ) )
                    {
                        new CGUIMessageBox ( m_pManager, "Error", "Could not load 'race' mod!", MB_BUTTON_OK | MB_ICON_INFO );
                    }
                }
            }
        }
    }
    else
    {
        new CGUIMessageBox ( m_pManager, "Information", "You have to select a server to connect to.", MB_BUTTON_OK | MB_ICON_INFO );
    }

    return true;
}


bool CServerBrowser::OnRefreshClick ( const CEGUI::EventArgs& Args )
{
    // Get the list again
    if ( !m_pServerList->Refresh () )
    {
        new CGUIMessageBox ( m_pManager, "Error", "Couldn't connect to serverlist", MB_BUTTON_OK | MB_ICON_INFO );
    }
    return true;
}


bool CServerBrowser::OnBackClick ( const CEGUI::EventArgs& Args )
{
    // Close the window
    m_pWindow->SetVisible ( false );
    m_pMainMenu->SetSubmenuOpen ( false );
    return true;
}
