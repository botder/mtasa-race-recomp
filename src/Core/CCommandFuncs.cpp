/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCommandFuncs.cpp
*  PURPOSE:     Handlers of the commands
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

void CCommandFuncs::Help ( const char* szParameters )
{
    CLocalGUI::GetSingleton ().EchoConsole ( "-----\n"
                                             "load <mod> <arguments...>\n"
                                             "unload\n"
                                             "exit/quit\n"
                                             "ver\n"
                                             "time\n"
                                             "-----\n" );
}


void CCommandFuncs::Exit ( const char* szParameters )
{
    // Unload the mod and the modules first
    CModManager::GetSingleton ().Unload ();
    CCore::GetSingleton ().DestroyGame ();
    CCore::GetSingleton ().DestroyMultiplayer ();
    CCore::GetSingleton ().DestroyNetwork ();

    delete CCore::GetSingletonPtr ();
    TerminateProcess ( GetCurrentProcess (), 0 );
}


void CCommandFuncs::Ver ( const char* szParameters )
{
    CLocalGUI::GetSingleton ().EchoConsole ( BLUE_VERSION_STRING );
}


void CCommandFuncs::Time ( const char* szParameters )
{
    CCore::GetSingleton ().GetGame ()->GetSettings ()->SetFrameLimiterEnabled ( true );

    char szTimeAndDate[255] = {'\0'};
    time_t rawtime;
    struct tm * timeinfo;

    time ( &rawtime );
    timeinfo = localtime ( &rawtime );

    sprintf ( szTimeAndDate, "* The time is %d:%02d:%02d", timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec );
    CLocalGUI::GetSingleton ().EchoChat ( szTimeAndDate, false );
}


void CCommandFuncs::Load ( const char* szParameters )
{
    // Copy the buffer
    char* szTemp = new char [ strlen ( szParameters ) + 16 ];
    strcpy ( szTemp, szParameters );

    // Split it up into mod name and the arguments
    char* szModName = strtok ( szTemp, " " );
    char* szArguments = strtok ( NULL, "\0" );

    // Load the mod with the given arguments
    CModManager::GetSingleton ().RequestLoad ( szModName, szArguments );

    // Free the temp buffer
    delete [] szTemp;
}


void CCommandFuncs::Unload ( const char* szParameters )
{
    // Any mod loaded?
    if ( CModManager::GetSingleton ().GetCurrentMod () )
    {
        // Unload it
        CModManager::GetSingleton ().RequestUnload ();
    }
    else
    {
        CCore::GetSingleton ().GetConsole ()->Print ( "No mod loaded!" );
    }
}
