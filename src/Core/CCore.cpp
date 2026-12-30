/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCore.cpp
*  PURPOSE:     Core class
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"
#include <accctrl.h>
#include <aclapi.h>

using std::string;

extern CModelManager* g_pModelManager;
extern CModelObjectManager* g_pModelObjectManager;

template<> CCore * CSingleton< CCore >::m_pSingleton = NULL;

BOOL AC_RestrictAccess( VOID )
{
    EXPLICIT_ACCESS NewAccess;
    PACL pTempDacl;
    HANDLE hProcess;
    DWORD dwFlags;
    DWORD dwErr;

    ///////////////////////////////////////////////
    // Get the HANDLE to the current process.
    hProcess = GetCurrentProcess();

    ///////////////////////////////////////////////
    // Setup which accesses we want to deny.
    dwFlags = GENERIC_WRITE|PROCESS_ALL_ACCESS|WRITE_DAC|DELETE|WRITE_OWNER|READ_CONTROL;

    ///////////////////////////////////////////////
    // Build our EXPLICIT_ACCESS structure.
    BuildExplicitAccessWithName( &NewAccess, "CURRENT_USER", dwFlags, DENY_ACCESS, NO_INHERITANCE );

    ///////////////////////////////////////////////
    // Create our Discretionary Access Control List.
    if ( ERROR_SUCCESS != (dwErr = SetEntriesInAcl( 1, &NewAccess, NULL, &pTempDacl )) )
    {
        return FALSE;
    }

    ////////////////////////////////////////////////
    // Set the new DACL to our current process.
    if ( ERROR_SUCCESS != (dwErr = SetSecurityInfo( hProcess, SE_KERNEL_OBJECT, DACL_SECURITY_INFORMATION, NULL, NULL, pTempDacl, NULL )) )
    {
        return FALSE;
    }

    ////////////////////////////////////////////////
    // Free the DACL (see msdn on SetEntriesInAcl)
    LocalFree( pTempDacl );
    CloseHandle( hProcess );

    return TRUE;
}


CCore::CCore ( void )
{
    AC_RestrictAccess ();

    // Initialize critical sections
    CCriticalSection::Initialize ();

    // Open the MTA registry key
    HKEY hkey = NULL;
    DWORD dwBufferSize = MAX_PATH;
    DWORD dwType = 0;
    RegOpenKey ( HKEY_LOCAL_MACHINE, "Software\\Multi Theft Auto: San Andreas", &hkey );
    if ( hkey )
    {
        // Read out the MTA installpath
        if ( RegQueryValueEx ( hkey, "", NULL, &dwType, (LPBYTE)m_szInstallRoot, &dwBufferSize ) != ERROR_SUCCESS )
        {
            MessageBox ( 0, "Multi Theft Auto has not been installed properly, please reinstall.", "Error", MB_OK );
            RegCloseKey ( hkey );
            TerminateProcess ( GetCurrentProcess (), 9 );
        }
    }
    RegCloseKey ( hkey );

    // Create our GUI manager
    m_pLocalGUI = new CLocalGUI ( );

    // Create our Direct3DData handler.
    m_pGraphics = new CGraphics ( m_pLocalGUI );

    // Create a logger instance.
    m_pLogger = new CLogger ( );

    // Create interaction objects.
    m_pClientVariables          = new CClientVariables ( );
    m_pBinds                    = new CBinds ( );
    m_pCommands                 = new CCommands ( );

    // Create the mod manager
    m_pModManager               = new CModManager ( );
    m_pResManager               = new CResManager ( );

    m_pfnMessageProcessor       = NULL;
    m_pMessageBox               = NULL;
    m_bFirstFrame               = true;
    m_bIsOfflineMod             = false;

    // Create our Direct3DData handler.
    m_pDirect3DData             = new CDirect3DData ( );

    // Create our XML parser
    m_pXML                      = new CXMLImpl ( );

    // Create hook objects.
    m_pFileSystemHook           = new CFileSystemHook ( );
    m_pDirect3DHookManager      = new CDirect3DHookManager ( );
    m_pDirectInputHookManager   = new CDirectInputHookManager ( );
    m_pMessageLoopHook          = new CMessageLoopHook ( );
    m_pSetCursorPosHook         = new CSetCursorPosHook ( );

    // Create tcp manager
    m_pTCPManager               = new CTCPManager ( );

    // Register internal commands.
    RegisterCommands ( );

    // Setup our hooks.
    m_pDirectInputHookManager->ApplyHook ( );
    m_pDirect3DHookManager->ApplyHook ( );
    m_pFileSystemHook->ApplyHook ( );
    m_pSetCursorPosHook->ApplyHook ( );
}


CCore::~CCore ( void )
{
    // Delete the mod manager
    delete m_pModManager;

    // Destroy an eventual message box
    SAFE_DELETE ( m_pMessageBox );

    // Destroy the modules
    DestroyNetwork ();
    DestroyMultiplayer ();
    DestroyGame ();

    // Remove global events
    CMessageLoopHook::GetSingleton ( ).RemoveHook ( );

    // Delete interaction objects.
    delete m_pClientVariables;
    delete m_pCommands;
    delete m_pBinds;

    // Delete XML
    delete m_pXML;

    // Delete hooks.
    delete m_pDirect3DData;
    delete m_pSetCursorPosHook;
    delete m_pFileSystemHook;
    delete m_pDirect3DHookManager;
    delete m_pDirectInputHookManager;
    delete m_pMessageLoopHook;

    // Delete the tcp manager
    delete m_pTCPManager;

    // Delete the GUI manager
    delete m_pGraphics;
    delete m_pLocalGUI;

    // Delete lazy subsystems
    delete m_pLogger;

    // Remove critical sections
    CCriticalSection::Shutdown ();
}


CConsoleInterface* CCore::GetConsole ( void )
{
    return m_pLocalGUI->GetConsole ();
}


CCommandsInterface* CCore::GetCommands ( void )
{
    return m_pCommands;
}


CGame* CCore::GetGame ( void )
{
    return m_pGame;
}


CGraphicsInterface* CCore::GetGraphics ( void )
{
    return m_pGraphics;
}


CModelManagerInterface* CCore::GetModelManager ( void )
{
    return g_pModelManager;
}


CModManagerInterface* CCore::GetModManager ( void )
{
    return m_pModManager;
}


CMultiplayer* CCore::GetMultiplayer ( void )
{
    return m_pMultiplayer;
}


CNet* CCore::GetNetwork ( void )
{
    return m_pNet;
}


CModelObjectManagerInterface* CCore::GetModelObjectManager ( void )
{
    return g_pModelObjectManager;
}


CXML* CCore::GetXML ( void )
{
    return m_pXML;
}


void CCore::ChatEcho ( const char* szText )
{
    m_pLocalGUI->EchoConsole ( szText );
    m_pLocalGUI->EchoChat ( szText, false );
}


void CCore::ChatEchoColor ( const char* szText, unsigned char R, unsigned char G, unsigned char B )
{
    CChat* pChat = m_pLocalGUI->GetChat ();
    if ( pChat )
    {
        pChat->SetTextColor ( CColor ( R, G, B ) );
    }

    // Echo it to the console and chat
    m_pLocalGUI->EchoConsole ( szText );
    m_pLocalGUI->EchoChat ( szText, true );
}


void CCore::ChatPrintf ( const char* szFormat, ... )
{
    // Convert it to a string buffer
    char szBuffer [1024];
    va_list ap;
    va_start ( ap, szFormat );
    _vsnprintf ( szBuffer, 1024, szFormat, ap );
    va_end ( ap );

    // Echo it to the console and chat
    m_pLocalGUI->EchoConsole ( szBuffer );
    m_pLocalGUI->EchoChat ( szBuffer, false );
}


void CCore::ChatPrintfColor ( const char* szFormat, unsigned char R, unsigned char G, unsigned char B, ... )
{
    if ( szFormat && m_pLocalGUI )
    {
        CChat* pChat = m_pLocalGUI->GetChat ();
        if ( pChat )
        {
            pChat->SetTextColor ( CColor ( R, G, B ) );
        }

        // Convert it to a string buffer
        char szBuffer [1024];
        va_list ap;
        va_start ( ap, B );
        _vsnprintf ( szBuffer, 1024, szFormat, ap );
        va_end ( ap );

        // Echo it to the console and chat
        m_pLocalGUI->EchoConsole ( szBuffer );
        m_pLocalGUI->EchoChat ( szBuffer, true );
    }
}


void CCore::SetConnected ( bool bConnected )
{
    m_pLocalGUI->GetMainMenu ()->SetIsIngame ( bConnected );
}


void CCore::SetOfflineMod ( bool bOffline )
{
    m_bIsOfflineMod = bOffline;
}


const char* CCore::GetInstallRoot ( void )
{
    return m_szInstallRoot;
}


char* CCore::GetModInstallRoot ( const char* szModName, char* szBuffer, size_t bufferSize )
{
    _snprintf ( szBuffer, bufferSize, "%s\\mods\\%s", m_szInstallRoot, szModName );
    return szBuffer;
}


void CCore::ForceCursorVisible ( bool bVisible )
{
    m_pLocalGUI->ForceCursorVisible ( bVisible );
}


void CCore::SetMessageProcessor ( pfnProcessMessage pfnMessageProcessor )
{
    m_pfnMessageProcessor = pfnMessageProcessor;
}


void CCore::ShowMessageBox ( const char* szText, const char* szTitle, bool bOkButton )
{
    if ( m_pMessageBox )
    {
        delete m_pMessageBox;
        m_pMessageBox = NULL;
    }

    // Create the message box
    if ( bOkButton )
    {
        m_pMessageBox = new CGUIMessageBox ( CLocalGUI::GetSingleton ().GetGUI (), szTitle, szText, MB_BUTTON_OK | MB_ICON_INFO );
    }
    else
    {
        m_pMessageBox = new CGUIMessageBox ( CLocalGUI::GetSingleton ().GetGUI (), szTitle, szText, MB_ICON_INFO );
    }
    m_pMessageBox->SetAutoDestroy ( false );
}


void CCore::RemoveMessageBox ( void )
{
    if ( m_pMessageBox )
    {
        delete m_pMessageBox;
        m_pMessageBox = NULL;
    }
}


void CCore::HideMainMenu ( void )
{
    m_pLocalGUI->GetMainMenu ()->SetVisible ( false );
    m_pLocalGUI->GetMainMenu ()->SetServerBrowserVisible ( false );
}


void CCore::SaveNick ( const char* szNick )
{
    char szHost [256];
    char szPort [256];

    // Keep the other values of the file
    {
        CConfig Config ( GetMtaPath ( "blue.conf" ).c_str () );
        if ( !Config.GetValue ( "LastHost", szHost, 1 ) )
            szHost [0] = 0;
        if ( !Config.GetValue ( "LastPort", szPort, 1 ) )
            szPort [0] = 0;
    }

    FILE* pFile = fopen ( GetMtaPath ( "blue.conf" ).c_str (), "w+" );
    if ( pFile )
    {
        fprintf ( pFile, "Nick %s\nLastHost %s\nLastPort %s\n", szNick, szHost, szPort );
        fclose ( pFile );
    }

    // Show it in the settings
    CLocalGUI::GetSingleton ().GetMainMenu ()->GetSettings ()->LoadNick ();
}


void CCore::CreateGame ( void )
{
    m_GameModule.LoadModule ( GetMtaPath ( "game_sa.dll" ) );

    // Get the interface initializer
    typedef CGame* ( *pfnGameInitializer ) ( void );
    pfnGameInitializer pGameInitializer = ( pfnGameInitializer ) m_GameModule.GetFunctionPointer ( "GetGameInterface" );
    if ( pGameInitializer )
    {
        m_pGame = pGameInitializer ();

        if ( m_pGame->GetGameVersion () == VERSION_UNKNOWN )
        {
            MessageBox ( 0, "Only GTA:SA version 1.0 is supported!", "Error", MB_OK|MB_ICONEXCLAMATION );
            TerminateProcess ( GetCurrentProcess (), 0 );
        }
    }
    else
    {
        MessageBox ( 0, "Game module could not be located!", "Error", MB_OK|MB_ICONEXCLAMATION );
        TerminateProcess ( GetCurrentProcess (), 0 );
    }
}


void CCore::CreateMultiplayer ( void )
{
    if ( m_pGame )
    {
        m_MultiplayerModule.LoadModule ( GetMtaPath ( "multiplayer_sa.dll" ) );

        // Get the interface initializer
        typedef CMultiplayer* ( *pfnMultiplayerInitializer ) ( CGame* );
        pfnMultiplayerInitializer pMultiplayerInitializer = ( pfnMultiplayerInitializer ) m_MultiplayerModule.GetFunctionPointer ( "InitMultiplayerInterface" );
        if ( pMultiplayerInitializer )
        {
            m_pMultiplayer = pMultiplayerInitializer ( m_pGame );
        }
        else
        {
            MessageBox ( 0, "Multiplayer module could not be located!", "Error", MB_OK|MB_ICONEXCLAMATION );
            TerminateProcess ( GetCurrentProcess (), 0 );
        }
    }
}


void CCore::CreateNetwork ( void )
{
    m_NetModule.LoadModule ( GetMtaPath ( "net.dll" ) );

    // Get the interface initializer
    typedef CNet* ( *pfnNetInitializer ) ( void );
    pfnNetInitializer pNetInitializer = ( pfnNetInitializer ) m_NetModule.GetFunctionPointer ( "InitNetInterface" );
    if ( pNetInitializer )
    {
        m_pNet = pNetInitializer ();
    }
    else
    {
        MessageBox ( 0, "Network module could not be located!", "Error", MB_OK|MB_ICONEXCLAMATION );
        TerminateProcess ( GetCurrentProcess (), 0 );
    }
}


void CCore::DestroyGame ( void )
{
    if ( m_pGame )
    {
        m_pGame->Terminate ();
        m_pGame = NULL;
    }

    m_GameModule.UnloadModule ();
}


void CCore::DestroyMultiplayer ( void )
{
    if ( m_pMultiplayer )
    {
        m_pMultiplayer = NULL;
    }

    m_MultiplayerModule.UnloadModule ();
}


void CCore::DestroyNetwork ( void )
{
    if ( m_pNet )
    {
        m_pNet = NULL;
    }

    m_NetModule.UnloadModule ();
}


void CCore::DoPreFramePulse ( void )
{
    // Notify the mod manager
    m_pModManager->DoPulsePreFrame ();
}


void CCore::DoPostFramePulse ( void )
{
    static short sWaitForMenu = 0;

    // Wait until the menu of the game is up before executing the command line
    if ( m_pGame->GetSystemState () == GS_FRONTEND )
    {
        if ( sWaitForMenu >= 250 )
        {
            if ( m_bFirstFrame )
            {
                m_bFirstFrame = false;

                char szCommandLine [512];
                strncpy ( szCommandLine, GetCommandLine (), 512 );

                // Is it a mtasa:// address? mtasa://[mod@]host[:port]
                if ( strnicmp ( szCommandLine, "mtasa://", 8 ) == 0 )
                {
                    char szMod [256];
                    char szArguments [256];
                    char* p = szCommandLine + strlen ( szCommandLine );
                    char* pMod = szMod + 255;
                    char* pAddress = szArguments + 255;

                    *pMod = 0;
                    *pAddress = 0;
                    bool bFoundAt = false;

                    // Go through it backwards
                    for ( ; p >= szCommandLine + 8; p-- )
                    {
                        if ( !bFoundAt && *p == '@' )
                        {
                            bFoundAt = true;
                        }
                        else if ( bFoundAt )
                        {
                            if ( pMod > szMod )
                            {
                                *( --pMod ) = *p;
                            }
                        }
                        else if ( pAddress > szArguments )
                        {
                            *( --pAddress ) = *p;
                        }
                    }

                    // Split up the host and the port
                    char szHost [64];
                    char szPort [12];


                    char* pHost = szHost;
                    char* pPort = szPort;
                    memset ( szHost, 0, 64 );
                    memset ( szPort, 0, 12 );
                    bool bFoundColon = false;
                    unsigned int uiLength = strlen ( pAddress );
                    for ( unsigned int i = 0; i < uiLength; i++ )
                    {
                        if ( !bFoundColon && pAddress [i] == ':' )
                        {
                            bFoundColon = true;
                        }
                        else if ( bFoundColon )
                        {
                            if ( pPort < szPort + 11 )
                            {
                                *( pPort++ ) = pAddress [i];
                            }
                        }
                        else if ( pHost < szHost + 63 )
                        {
                            *( pHost++ ) = pAddress [i];
                        }
                    }

                    unsigned short usPort = 22003;
                    if ( strlen ( szPort ) > 0 )
                    {
                        usPort = atoi ( szPort );
                    }

                    // Get the nickname
                    char szNick [256];
                    memset ( szNick, 0, 256 );
                    CConfig Config ( GetMtaPath ( "blue.conf" ).c_str () );
                    if ( Config.Exists () )
                    {
                        Config.GetValue ( "Nick", szNick, 1 );
                    }
                    if ( strlen ( szNick ) == 0 )
                    {
                        strcpy ( szNick, "Player" );
                    }

                    // Put together the arguments for the mod
                    szArguments [255] = 0;
                    if ( strlen ( szHost ) > 0 )
                    {
                        _snprintf ( szArguments, 255, "%s %s %u", szNick, szHost, usPort );
                    }
                    else
                    {
                        szArguments [0] = 0;
                    }

                    if ( !m_pModManager->Load ( pMod, szArguments ) )
                    {
                        char szError [128];
                        _snprintf ( szError, 128, "Error executing URL ('%s')", szCommandLine );
                        new CGUIMessageBox ( m_pLocalGUI->GetGUI (), "Error", szError, MB_BUTTON_OK | MB_ICON_ERROR );
                    }
                }
                else
                {
                    // -l <mod> [<arguments>] loads a mod
                    char* szOption = strtok ( szCommandLine, " " );
                    char* szMod = strtok ( NULL, " " );
                    char* szArguments = strtok ( NULL, "\0" );
                    if ( szOption && szMod && strcmp ( szOption, "-l" ) == 0 )
                    {
                        if ( !m_pModManager->Load ( szMod, szArguments ) )
                        {
                            char szError [128];
                            _snprintf ( szError, 128, "Error running mod specified in command line ('%s')", szMod );
                            new CGUIMessageBox ( m_pLocalGUI->GetGUI (), "Error", szError, MB_BUTTON_OK | MB_ICON_ERROR );
                        }
                    }
                }
            }
        }
        else
        {
            sWaitForMenu++;
        }
    }

    // Notify the mod manager
    m_pModManager->DoPulsePostFrame ();
}


void CCore::RegisterCommands ( void )
{
    m_pCommands->Add ( "help",      CCommandFuncs::Help );
    m_pCommands->Add ( "exit",      CCommandFuncs::Exit );
    m_pCommands->Add ( "quit",      CCommandFuncs::Exit );
    m_pCommands->Add ( "ver",       CCommandFuncs::Ver );
    m_pCommands->Add ( "time",      CCommandFuncs::Time );
    m_pCommands->Add ( "load",      CCommandFuncs::Load );
    m_pCommands->Add ( "unload",    CCommandFuncs::Unload );
}


bool CCore::IsValidNick ( const char* szNick )
{
    // Too short or too long?
    unsigned int uiLength = strlen ( szNick );
    if ( uiLength == 0 || uiLength > 22 )
        return false;

    // Any invalid character?
    for ( unsigned int i = 0; i < uiLength; i++ )
    {
        if ( szNick [i] == '\n' || szNick [i] == '\r' || szNick [i] == ' ' )
            return false;
    }

    return true;
}
