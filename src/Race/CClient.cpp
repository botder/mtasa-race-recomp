/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        CClient.cpp
*  PURPOSE:     Main client module class
*
*****************************************************************************/

#include "StdInc.h"

CCoreInterface* g_pCore = NULL;
CGame* g_pGame = NULL;
CMultiplayer* g_pMultiplayer = NULL;
CNet* g_pNet = NULL;
CClientGame* g_pClientGame = NULL;

void CClient::ClientInitialize ( const char* szArguments, CCoreInterface* pCore )
{
    // Init the global pointers to the interfaces
    g_pCore = pCore;
    g_pGame = pCore->GetGame ();
    g_pMultiplayer = pCore->GetMultiplayer ();
    g_pNet = pCore->GetNetwork ();

    pCore->SetOfflineMod ( false );

    // Register our local commands
    g_pCore->GetCommands ()->Add ( "dbg_pools", COMMAND_DebugPools );
    g_pCore->GetCommands ()->Add ( "help", COMMAND_Help );
    pCore->GetCommands ()->Add ( "disconnect", COMMAND_Disconnect );
    pCore->GetCommands ()->Add ( "server", COMMAND_Server );
    pCore->GetCommands ()->Add ( "say", COMMAND_Say );
    pCore->GetCommands ()->Add ( "msg", COMMAND_PrivateMessage );
    pCore->GetCommands ()->Add ( "slap", COMMAND_Slap );
    pCore->GetCommands ()->Add ( "pm", COMMAND_PrivateMessage );
    pCore->GetCommands ()->Add ( "nick", COMMAND_Nick );
    pCore->GetCommands ()->Add ( "ignore", COMMAND_Ignore );
    pCore->GetCommands ()->Add ( "kill", COMMAND_Kill );
    pCore->GetCommands ()->Add ( "maps", COMMAND_Races );
    pCore->GetCommands ()->Add ( "races", COMMAND_Races );
    pCore->GetCommands ()->Add ( "vote", COMMAND_Vote );
    pCore->GetCommands ()->Add ( "rcon", COMMAND_Rcon );
    pCore->GetCommands ()->Add ( "rcon_login", COMMAND_RconLogin );

    // Got any arguments?
    if ( szArguments && strlen ( szArguments ) > 0 )
    {
        // Parse the arguments (format nick host port <pass>)
        char* szTemp = new char [ strlen ( szArguments ) + 1 ];
        strcpy ( szTemp, szArguments );

        // Split it up
        char* szNick = strtok ( szTemp, " " );
        char* szHost = strtok ( NULL, " " );
        char* szPort = strtok ( NULL, " " );
        char* szPass = strtok ( NULL, " " );

        // Got enough arguments?
        if ( szNick && szHost && szPort )
        {
            // Create clientgame
            g_pClientGame = new CClientGame;

            // Connect
            g_pCore->GetConsole ()->Echo ( "Connecting..." );
            g_pClientGame->StartGame ( szNick, szHost, atoi ( szPort ), szPass );
        }
        else
        {
            g_pCore->GetConsole ()->Print ( "race: not enough arguments" );
            g_pCore->GetModManager ()->RequestUnload ();
        }

        // Delete the temp buffer
        delete [] szTemp;
    }
    else
    {
        g_pCore->GetConsole ()->Print ( "race: arguments are 'nick host port <pass>'" );
        g_pCore->GetModManager ()->RequestUnload ();
    }
}


void CClient::PostFrameExecutionHandler ( void )
{
    // If the client modification is loaded, pulse it
    if ( g_pClientGame )
    {
        g_pClientGame->DoPulse ();
    }
}


bool CClient::ProcessCommand ( const char* szCommandLine )
{
    return false;
}


bool CClient::HandleException ( CExceptionInformation* pExceptionInformation )
{
    if ( g_pClientGame && pExceptionInformation )
    {
        g_pClientGame->HandleException ( pExceptionInformation );
    }

    return false;
}


void CClient::ClientShutdown ( void )
{
    g_pCore->GetCommands ()->DeleteAll ();

    // If the client modification is loaded, delete it
    if ( g_pClientGame )
    {
        delete g_pClientGame;
        g_pClientGame = NULL;
    }
}


void CClient::PreFrameExecutionHandler ( void )
{
}
