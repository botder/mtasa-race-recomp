/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CModManager.cpp
*  PURPOSE:     Mod manager
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"
#include <dbghelp.h>
#include <shellapi.h>

typedef BOOL (WINAPI *MINIDUMPWRITEDUMP)(HANDLE hProcess, DWORD dwPid, HANDLE hFile, MINIDUMP_TYPE DumpType,
                                    CONST PMINIDUMP_EXCEPTION_INFORMATION ExceptionParam,
                                    CONST PMINIDUMP_USER_STREAM_INFORMATION UserStreamParam,
                                    CONST PMINIDUMP_CALLBACK_INFORMATION CallbackParam
                                    );

template<> CModManager * CSingleton < CModManager > ::m_pSingleton = NULL;

CModManager::CModManager ( void )
{
    // Init
    m_pHeadMod = NULL;
    m_hClientDLL = NULL;
    m_pClientBase = NULL;

    m_bUnloadRequested = false;
    m_szRequestedMod = NULL;
    m_szRequestedModArguments = NULL;

    // Default mod name defaults to "default"
    m_szDefaultModName = new char [ strlen ( "default" ) + 1 ];
    strcpy ( m_szDefaultModName, "default" );

    // Grab path to MTA installation folder
    char szModsRoot[MAX_PATH] = {'\0'};
    _snprintf ( szModsRoot, MAX_PATH, "%s\\mods", CCore::GetSingleton().GetInstallRoot() );

    // Load the modlist from the folders in "mta/mods"
    InitializeModList ( szModsRoot );

    // Set up our exception handler
    SetCrashHandlerFilter ( HandleExceptionGlobal );
}


CModManager::~CModManager ( void )
{
    // Unload the current loaded mod (if loaded)
    Unload ();

    // Free up the modlist
    Clear ();

    // Free our strings
    if ( m_szDefaultModName )
    {
        delete [] m_szDefaultModName;
    }

    if ( m_szRequestedMod )
    {
        delete [] m_szRequestedMod;
    }

    if ( m_szRequestedModArguments )
    {
        delete [] m_szRequestedModArguments;
    }
}


void CModManager::RequestLoad ( const char* szModName, const char* szArguments )
{
    // Reset an eventual old request (and free our strings)
    ClearRequest ();

    // An unload is now requested
    m_bUnloadRequested = true;

    // Requested a mod name?
    if ( szModName )
    {
        // Store it
        m_szRequestedMod = new char [ strlen ( szModName ) + 1 ];
        strcpy ( m_szRequestedMod, szModName );

        // Arguments?
        if ( szArguments )
        {
            m_szRequestedModArguments = new char [ strlen ( szArguments ) + 1 ];
            strcpy ( m_szRequestedModArguments, szArguments );
        }
    }
}


void CModManager::RequestLoadDefault ( const char* szArguments )
{
    RequestLoad ( m_szDefaultModName, szArguments );
}


void CModManager::RequestUnload ( void )
{
    RequestLoad ( NULL, NULL );
}


void CModManager::ClearRequest ( void )
{
    // Free the old mod name
    if ( m_szRequestedMod )
    {
        delete [] m_szRequestedMod;
        m_szRequestedMod = NULL;
    }

    // Free the old mod arguments
    if ( m_szRequestedModArguments )
    {
        delete [] m_szRequestedModArguments;
        m_szRequestedModArguments = NULL;
    }

    // No unload requested now
    m_bUnloadRequested = false;
}


CClientBase* CModManager::Load ( const char* szName, const char* szArguments )
{
    char szOriginalDirectory[255] = {'\0'};
    char szMTADirectory[255] = {'\0'};

    // Make sure we haven't already loaded a mod
    Unload ();

    // Get the entry for the given name
    CModManagerMod* pMod = FindEntry ( szName );
    if ( pMod == NULL )
    {
        return NULL;
    }

    // Change the current directory
    GetCurrentDirectory ( 255, szOriginalDirectory );
    _snprintf ( szMTADirectory, 255, "%s\\mta", szOriginalDirectory );
    SetCurrentDirectory ( szMTADirectory );

    // Load the library
    m_hClientDLL = LoadLibrary ( pMod->szClientDLLPath );
    if ( !m_hClientDLL )
    {
        return NULL;
    }

    // Get the address of InitClient
    typedef CClientBase* (__cdecl pfnClientInitializer) ( void );     /* FIXME: Should probably not be here */
    pfnClientInitializer* pClientInitializer = reinterpret_cast < pfnClientInitializer* > ( GetProcAddress ( m_hClientDLL, "InitClient" ) );
    if ( pClientInitializer == NULL )
    {
        FreeLibrary ( m_hClientDLL );
        return NULL;
    }

    // Return the current directory to its normal
    SetCurrentDirectory ( szOriginalDirectory );

    // Call InitClient and store the Client interface in m_pClientBase
    m_pClientBase = pClientInitializer ();

    // Call the client base initializer
    if ( m_pClientBase )
    {
        m_pClientBase->ClientInitialize ( szArguments, CCore::GetSingletonPtr () );
    }

    // Return the interface
    return m_pClientBase;
}


void CModManager::Unload ( void )
{
    // If a mod is loaded, we call m_pClientBase->ClientShutdown and then free the library
    if ( m_hClientDLL != NULL )
    {
        // Call m_pClientBase->ClientShutdown
        if ( m_pClientBase )
        {
            m_pClientBase->ClientShutdown ();
            m_pClientBase = NULL;
        }

        // Unregister the commands it had registered
        CCore::GetSingleton ().GetCommands ()->DeleteAll ();

        // Free the Client DLL
        FreeLibrary ( m_hClientDLL );
        m_hClientDLL = NULL;

        // Reset chatbox status (so it won't prevent further input), and clear it
        CLocalGUI::GetSingleton ().GetChat ()->SetInputEnabled ( false );
        CLocalGUI::GetSingleton ().GetChat ()->Clear ();

        // NULL the message processor
        CCore::GetSingleton ().SetClientMessageProcessor ( NULL );

        // Remove the models
        CCore::GetSingletonPtr ()->GetModelObjectManager ()->DestroyAll ();
        CCore::GetSingleton ().GetModelManager ()->RemoveAll ();

        // Reset the modules
        CCore::GetSingleton ().GetGame ()->Reset ();
        CCore::GetSingleton ().GetMultiplayer ()->Reset ();
        CCore::GetSingleton ().GetNetwork ()->Reset ();

        // Force the mainmenu back
        CLocalGUI::GetSingleton ().GetMainMenu ()->SetIsIngame ( false );
        CLocalGUI::GetSingleton ().GetMainMenu ()->SetVisible ( true );
    }
}


void CModManager::DoPulsePreFrame ( void )
{
    if ( m_pClientBase )
    {
        m_pClientBase->PreFrameExecutionHandler ();
    }
}


void CModManager::DoPulsePostFrame ( void )
{
    // Load/unload requested?
    if ( m_bUnloadRequested )
    {
        // Unload the current mod
        Unload ();

        // Load a new mod?
        if ( m_szRequestedMod )
        {
            Load ( m_szRequestedMod, m_szRequestedModArguments );
        }

        // Clear the request
        ClearRequest ();
    }

    // Pulse the client
    if ( m_pClientBase )
    {
        m_pClientBase->PostFrameExecutionHandler ();
    }

    // Load/unload requested?
    if ( m_bUnloadRequested )
    {
        // Unload the current mod
        Unload ();

        // Load a new mod?
        if ( m_szRequestedMod )
        {
            Load ( m_szRequestedMod, m_szRequestedModArguments );
        }

        // Clear the request
        ClearRequest ();
    }
}


CClientBase* CModManager::GetCurrentMod ( void )
{
    return m_pClientBase;
}


long WINAPI CModManager::HandleExceptionGlobal ( _EXCEPTION_POINTERS* pException )
{
    // Create the exception information class
    CExceptionInformation_Impl* pExceptionInformation = new CExceptionInformation_Impl;
    pExceptionInformation->Set ( pException->ExceptionRecord->ExceptionCode, pException );

    // Grab the mod manager
    CModManager* pModManager = CModManager::GetSingletonPtr ();
    if ( pModManager )
    {
        // Got a client?
        if ( pModManager->m_pClientBase )
        {
            // Protect us from "double-faults"
            try
            {
                // Let the client handle it. If it could, continue the execution
                if ( pModManager->m_pClientBase->HandleException ( pExceptionInformation ) )
                {
                    // Delete the exception record and continue to search the exception stack
                    delete pExceptionInformation;
                    return EXCEPTION_CONTINUE_SEARCH;
                }

                // The client wants us to terminate the process
                DumpCoreLog ( pException, pExceptionInformation );
                DumpMiniDump ( pException );
                TerminateProcess ( GetCurrentProcess (), 1 );
            }
            catch ( ... )
            {
                // Double-fault, terminate the process
                DumpCoreLog ( pException, pExceptionInformation );
                DumpMiniDump ( pException );
                TerminateProcess ( GetCurrentProcess (), 1 );
            }
        }
    }

    // Terminate the process
    DumpCoreLog ( pException, pExceptionInformation );
    DumpMiniDump ( pException );
    TerminateProcess ( GetCurrentProcess (), 1 );
    return EXCEPTION_CONTINUE_SEARCH;
}


void CModManager::DumpCoreLog ( _EXCEPTION_POINTERS* pException, CExceptionInformation* pExceptionInformation )
{
    // Write a log with the generic exception information
    FILE* pFile = fopen ( "mta\\core.log", "a+" );
    if ( pFile )
    {
        // Header
        fprintf ( pFile, "%s", "** -- Unhandled exception -- **\n\n" );

        // Write the mod name
        fprintf ( pFile, "Mod name = %s\n", "TODO" );

        // Write the time
        time_t timeTemp;
        time ( &timeTemp );
        fprintf ( pFile, "Time = %s", ctime ( &timeTemp ) );

        // Write the basic exception information
        fprintf ( pFile, "Code = 0x%08X\n", pExceptionInformation->GetCode () );
        fprintf ( pFile, "Offset = 0x%08X\n\n", pExceptionInformation->GetOffset () );

        // Write the register info
        fprintf ( pFile, "EAX=%08X  EBX=%08X  ECX=%08X  EDX=%08X  ESI=%08X\n" \
                         "EDI=%08X  EBP=%08X  ESP=%08X  EIP=%08X  FLG=%08X\n" \
                         "CS=%04X   DS=%04X  SS=%04X  ES=%04X   " \
                         "FS=%04X  GS=%04X\n\n",
                         pException->ContextRecord->Eax,
                         pException->ContextRecord->Ebx,
                         pException->ContextRecord->Ecx,
                         pException->ContextRecord->Edx,
                         pException->ContextRecord->Esi,
                         pException->ContextRecord->Edi,
                         pException->ContextRecord->Ebp,
                         pException->ContextRecord->Esp,
                         pException->ContextRecord->Eip,
                         pException->ContextRecord->EFlags,
                         pException->ContextRecord->SegCs,
                         pException->ContextRecord->SegDs,
                         pException->ContextRecord->SegSs,
                         pException->ContextRecord->SegEs,
                         pException->ContextRecord->SegFs,
                         pException->ContextRecord->SegGs );

        // End of unhandled exception
        fprintf ( pFile, "%s", "** -- End of unhandled exception -- **\n\n\n" );

        // Close the file
        fclose ( pFile );
    }

    // The original doesn't use the version
    CGame* pGame = CCore::GetSingleton ().GetGame ();
    if ( pGame )
    {
        pGame->GetGameVersion ();
    }

    // Populate arguments for the error reporter
    char szBuffer [2048];
    _snprintf ( szBuffer, 2048, "0x%08X", pExceptionInformation->GetOffset () );

    // Grab the GTA install path
    HKEY hkey = NULL;
    DWORD dwBufferSize = MAX_PATH;
    char szGTASARoot [MAX_PATH];
    szGTASARoot [0] = 0;
    DWORD dwType = 0;
    RegOpenKey ( HKEY_LOCAL_MACHINE, "Software\\Multi Theft Auto: San Andreas", &hkey );
    if ( hkey )
    {
        RegQueryValueEx ( hkey, "GTA:SA Path", NULL, &dwType, (LPBYTE)szGTASARoot, &dwBufferSize );
        RegCloseKey ( hkey );
    }

    if ( szGTASARoot [0] != 0 )
    {
        // Append \MTA\MTA Error Reporter.exe
        size_t sizeRoot = strlen ( szGTASARoot );
        if ( szGTASARoot [sizeRoot-1] != '\\' )
        {
            szGTASARoot [sizeRoot] = '\\';
            szGTASARoot [sizeRoot+1] = 0;
        }

        char szMTASARoot [MAX_PATH];
        strcat ( szGTASARoot, "MTA" );
        strcpy ( szMTASARoot, szGTASARoot );
        strcat ( szGTASARoot, "\\MTA Error Reporter.exe" );

        // Launch the error reporter
        ShellExecute ( 0, "open", szGTASARoot, szBuffer, szMTASARoot, 1 );
    }
    else
    {
        ShellExecute ( 0, "open", "MTA Error Reporter.exe", szBuffer, "mta", 1 );
    }
}


void CModManager::DumpMiniDump ( _EXCEPTION_POINTERS* pException )
{
    // Try to load the DLL in our directory
    HMODULE hDll = NULL;
    char szDbgHelpPath [MAX_PATH];
    if ( GetModuleFileName ( NULL, szDbgHelpPath, MAX_PATH ) )
    {
        char* pSlash = _tcsrchr ( szDbgHelpPath, '\\' );
        if ( pSlash )
        {
            _tcscpy ( pSlash + 1, "DBGHELP.DLL" );
            hDll = LoadLibrary ( szDbgHelpPath );
        }
    }

    // If we couldn't load the one in our dir, load any version available
    if ( !hDll )
    {
        hDll = LoadLibrary( "DBGHELP.DLL" );
    }

    // We could load a dll?
    if ( hDll )
    {
        // Grab the MiniDumpWriteDump proc address
        MINIDUMPWRITEDUMP pDump = reinterpret_cast < MINIDUMPWRITEDUMP > ( GetProcAddress( hDll, "MiniDumpWriteDump" ) );
        if ( pDump )
        {
            // Create the file
            HANDLE hFile = CreateFile ( "mta\\core.dmp", GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
            if ( hFile != INVALID_HANDLE_VALUE )
            {
                // Create an exception information struct
                _MINIDUMP_EXCEPTION_INFORMATION ExInfo;
                ExInfo.ThreadId = GetCurrentThreadId ();
                ExInfo.ExceptionPointers = pException;
                ExInfo.ClientPointers = FALSE;

                // Write the dump
                pDump ( GetCurrentProcess(), GetCurrentProcessId(), hFile, MiniDumpNormal, &ExInfo, NULL, NULL );

                // Close the dumpfile
                CloseHandle ( hFile );
            }
        }

        // Free the DLL again
        FreeLibrary ( hDll );
    }
}


void CModManager::InitializeModList ( const char* szModFolderPath )
{
    // Variables used to search the mod directory
    WIN32_FIND_DATAA FindData;
    HANDLE hFind;

    // Allocate a string with length of path + 5 letters to store searchpath plus "\*.*"
    size_t sizeWildchars = strlen ( szModFolderPath ) + 10;
    char* szPathWildchars = new char [ sizeWildchars ];
    _snprintf ( szPathWildchars, sizeWildchars, "%s\\*.*", szModFolderPath );

    // Set the working directory to the MTA folder
    CFilePathTranslator pFilePathTranslator;
    pFilePathTranslator.SetCurrentWorkingDirectory ( "mta" );

    // Create a search
    hFind = FindFirstFile ( szPathWildchars, &FindData );

    // Free the searchstring
    delete [] szPathWildchars;

    // If we found a first file ...
    if ( hFind != INVALID_HANDLE_VALUE )
    {
        // Add it to the list
        VerifyAndAddEntry ( szModFolderPath, FindData.cFileName );

        // Search until there aren't any files left
        while ( FindNextFile ( hFind, &FindData ) == TRUE )
        {
            VerifyAndAddEntry ( szModFolderPath, FindData.cFileName );
        }

        // End the search
        FindClose ( hFind );
    }

    // Reset the working directory
    pFilePathTranslator.UnSetCurrentWorkingDirectory ();
}


void CModManager::VerifyAndAddEntry ( const char* szModFolderPath, const char* szName )
{
    char szDebugString[255] = {'\0'};

    // Name musn't be a . or .. link or we might load unwanted libraries
    if ( ( strcmp ( szName, "." ) != 0) &&
         ( strcmp ( szName, ".." ) != 0 ) )
    {
        // Put together a modpath string and a MTA-relative path to Client(_d).dll
        char* szModPath = new char [ strlen ( szModFolderPath) + strlen ( szName ) + 64 ];
        sprintf ( szModPath, "%s\\%s", szModFolderPath, szName );

        char* szClientDLL = new char [ strlen ( szModPath ) + 32 ];
        sprintf ( szClientDLL, "%s\\%s", szModPath, CMODMANAGER_CLIENTDLL );

        // Attempt to load the primary client DLL
        HMODULE hDLL = LoadLibrary ( szClientDLL );
        if (hDLL != 0)
        {
            // Check if InitClient symbol exists
            if ( GetProcAddress ( hDLL, "InitClient" ) != NULL )
            {
                // Add it to the list
                AddEntry ( szName, szClientDLL );
                sprintf ( szDebugString, "Added %s to mod manager...", szName );
            }

            // Free the DLL
            FreeLibrary ( hDLL );
        }

        // Free the strings
        delete [] szClientDLL;
        delete [] szModPath;
    }
}


void CModManager::AddEntry ( const char* szName, const char* szClientDLLPath )
{
    // Create a CModManagerMod instance and initialize it
    CModManagerMod* pMod = new CModManagerMod;
    pMod->szName = new char [ strlen ( szName ) + 1 ];
    pMod->szClientDLLPath = new char [ strlen ( szClientDLLPath ) + 1 ];
    pMod->pNext = NULL;

    // Copy over name and path
    strcpy ( pMod->szName, szName );
    strcpy ( pMod->szClientDLLPath, szClientDLLPath );

    // Add it to the linked list
    if ( m_pHeadMod != NULL )
    {
        CModManagerMod* pCurrent = m_pHeadMod;
        while ( pCurrent->pNext != NULL )
        {
            pCurrent = pCurrent->pNext;
        }

        pCurrent->pNext = pMod;
    }
    else
    {
        m_pHeadMod = pMod;
    }
}


CModManagerMod* CModManager::FindEntry ( const char* szName )
{
    // Go through the list until szName matches an item's name or we reach the end
    CModManagerMod* pCurrent = m_pHeadMod;
    while ( ( pCurrent != NULL) && ( strcmp ( pCurrent->szName, szName ) != 0 ) )
    {
        pCurrent = pCurrent->pNext;
    }

    // If we didn't reach the end, we found our match
    if ( pCurrent != NULL )
    {
        return pCurrent;
    }
    else
    {
        return NULL;
    }
}


void CModManager::Clear ( void )
{
    // Temp variables
    CModManagerMod* pCurrent = m_pHeadMod;
    CModManagerMod* pNext = NULL;

    // Clear all mod structures and strings in the linked list
    while ( pCurrent != NULL )
    {
        pNext = pCurrent->pNext;
        delete [] pCurrent->szName;
        delete [] pCurrent->szClientDLLPath;
        delete pCurrent;
        pCurrent = pNext;
    }

    // If InitializeModList is called after this (if refreshing), AddMod () will crash if this isn't set to NULL
    m_pHeadMod = NULL;
}
