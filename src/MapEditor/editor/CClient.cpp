#include "StdInc.h"

CCoreInterface* g_pCore = NULL;
CGame* g_pGame = NULL;
CMultiplayer* g_pMultiplayer = NULL;
CKeyBindsInterface* g_pKeyBinds = NULL;
CEditor* g_pEditor = NULL;

void Command_DebugPools ( const char* szParameters );


void RenderHook ( void )
{
    if ( g_pEditor )
    {
        g_pEditor->Render ();
    }
}


void CClient::PreFrameExecutionHandler ( void )
{
    if ( g_pEditor )
    {
        g_pEditor->PreFrame ();
    }
}


void CClient::PostFrameExecutionHandler ( void )
{
    if ( g_pEditor )
    {
        g_pEditor->DoPulse ();
    }
}


bool CClient::ProcessCommand ( const char* szCommandLine )
{
    return false;
}


bool CClient::HandleException ( CExceptionInformation* pExceptionInformation )
{
    if ( g_pEditor && pExceptionInformation )
    {
        g_pEditor->HandleException ( pExceptionInformation );
    }
    return false;
}


void CClient::ClientInitialize ( const char* szArguments, CCoreInterface* pCoreInterface )
{
    g_pCore = pCoreInterface;
    g_pGame = pCoreInterface->GetGame ();
    g_pMultiplayer = pCoreInterface->GetMultiplayer ();
    // The editor expects the key binds in the slot where sdk/core has GetNetwork
    g_pKeyBinds = reinterpret_cast < CKeyBindsInterface* > ( pCoreInterface->GetNetwork () );

    g_pCore->SetOfflineMod ( true );
    pCoreInterface->GetCommands ()->Add ( "dbg_pools", Command_DebugPools );
    g_pGame->SetRenderHook ( RenderHook );

    g_pEditor = new CEditor;

    g_pCore->SetConnected ( true );
    g_pCore->RemoveMessageBox ();

    if ( g_pGame->GetSystemState () != 9 )
    {
        g_pGame->StartGame ();
    }
}


void CClient::ClientShutdown ( void )
{
    if ( g_pEditor )
    {
        delete g_pEditor;
        g_pEditor = NULL;
    }

    g_pGame->SetRenderHook ( NULL );
}
