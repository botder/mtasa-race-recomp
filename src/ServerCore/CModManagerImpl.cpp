/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        CModManagerImpl.cpp
*  PURPOSE:     Mod manager class
*
*****************************************************************************/

#include "CModManagerImpl.h"
#include <direct.h>
#include <stdio.h>

CModManagerImpl::CModManagerImpl ( CServerImpl* pServer )
{
    // Init
    m_pServer = pServer;
    m_pBase = NULL;
    m_szModPath [0] = 0;

    // The original passes 300 here although the buffer has MAX_PATH bytes
    getcwd ( m_szServerPath, 300 );
}


CModManagerImpl::~CModManagerImpl ( void )
{
    // Make sure the mod is unloaded
    Unload ();
}


bool CModManagerImpl::RequestLoad ( const char* szModName )
{
    // TODO
    return false;
}


bool CModManagerImpl::IsModLoaded ( void )
{
    return m_pBase != NULL;
}


CServerBase* CModManagerImpl::GetCurrentMod ( void )
{
    return m_pBase;
}


bool CModManagerImpl::Load ( const char* szModName )
{
    // Make the string path to the mod library
    char szFilename [256];
    sprintf ( m_szModPath, "mods\\%s", szModName );
    sprintf ( szFilename, "%s.dll", szModName );

    // Change to the mod's directory
    ChangeToModPath ();

    // Attempt to load it
    if ( !m_Library.Load ( szFilename ) )
    {
        // Failed
        printf ( "\nERROR: Loading mod (%s) failed!\n", szFilename );
        return false;
    }

    // Grab the initialization procedure
    InitServer* pfnInitServer = (InitServer*) ( m_Library.GetProcedureAddress ( "InitServer" ) );
    if ( !pfnInitServer )
    {
        // Unload the library
        m_Library.Unload ();
        ChangeToServerPath ();

        // Report the error
        printf ( "\nERROR: No function named 'InitServer' in '%s'!\n", szFilename );
        return false;
    }

    // Call the InitServer procedure to get the interface
    m_pBase = pfnInitServer ();
    if ( !m_pBase )
    {
        // Unload the library
        m_Library.Unload ();
        ChangeToServerPath ();

        // Report the error
        printf ( "\nERROR: Initialization function in '%s' failed!\n", szFilename );
        return false;
    }

    // Call the initialization procedure in the interface
    m_pBase->ServerInitialize ( m_pServer );

    // Start the mod up
    if ( !m_pBase->ServerStartup () )
    {
        // Unload the mod again
        ChangeToServerPath ();
        Unload ();
        return false;
    }

    // Success
    return true;
}


void CModManagerImpl::Unload ( void )
{
    // Got a mod loaded?
    if ( m_pBase )
    {
        // Call the mod's shutdown procedure
        ChangeToModPath ();
        m_pBase->ServerShutdown ();
        m_pBase = NULL;

        // Unload the library
        m_Library.Unload ();
        ChangeToServerPath ();
    }
}


void CModManagerImpl::DoPulse ( void )
{
    // Got a mod loaded?
    if ( m_pBase )
    {
        // Pulse the mod
        ChangeToModPath ();
        m_pBase->DoPulse ();
        ChangeToServerPath ();
    }
}


bool CModManagerImpl::IsFinished ( void )
{
    if ( m_pBase )
    {
        return m_pBase->IsFinished ();
    }

    return true;
}


void CModManagerImpl::GetTag ( char* szInfoTag, int iInfoTag )
{
    if ( m_pBase )
    {
        ChangeToModPath ();
        m_pBase->GetTag ( szInfoTag, iInfoTag );
        ChangeToServerPath ();
    }
}


void CModManagerImpl::HandleInput ( const char* szCommand )
{
    if ( m_pBase )
    {
        ChangeToModPath ();
        m_pBase->HandleInput ( (char*)szCommand );
        ChangeToServerPath ();
    }
}


void CModManagerImpl::ChangeToModPath ( void )
{
    chdir ( m_szModPath );
}


void CModManagerImpl::ChangeToServerPath ( void )
{
    chdir ( m_szServerPath );
}


// Dropped by the linker, so not in the program. It stands in for an unknown unused function, see "Inferred parts" in README.md.
int UnusedLeaf ( int a );

int UnusedCaller ( int a )
{
    a += 23;
    a = UnusedLeaf ( a );
    return a;
}
