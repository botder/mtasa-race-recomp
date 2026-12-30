/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCommands.cpp
*  PURPOSE:     Command manager
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

using std::string;

template<> CCommands * CSingleton< CCommands >::m_pSingleton = NULL;

CCommands::CCommands ( void )
{
}


CCommands::~CCommands ( void )
{
}


void CCommands::Add ( const char* szCommand, PFNCOMMANDHANDLER pfnHandler )
{
    COMMANDENTRY Command;

    // Copy the command name to the new command entry.
    strncpy ( Command.szCommandName, szCommand,
              GET_LENGTH_BOUND ( MAX_COMMAND_NAME_LENGTH, strlen ( szCommand ) + 1 ) );

    // Set the command.
    Command.pfnCmdFunc = pfnHandler;

    // Insert it into the list.
    m_CommandList.insertAtFront ( Command );
}


unsigned int CCommands::Count ( void )
{
    return m_CommandList.getNumElements ();
}


bool CCommands::Exists ( const char* szCommand )
{
    return Get ( szCommand ) != NULL;
}


bool CCommands::Execute ( const char* szCommandLine )
{
    // Parse out the command name and command line
    string strCmd;
    string strCmdLine;

    CLocalGUI::GetSingleton ().GetConsole ()->GetCommandInfo ( szCommandLine, strCmd, strCmdLine );

    // Try to execute it
    return Execute ( strCmd.c_str (), strCmdLine.c_str () );
}


bool CCommands::Execute ( const char* szCommand, const char* szParameters )
{
    // Grab the command
    COMMANDENTRY* pEntry = Get ( szCommand );
    if ( pEntry )
    {
        // Execute it
        pEntry->pfnCmdFunc ( szParameters );
        return true;
    }

    return false;
}


void CCommands::Delete ( const char* szCommand )
{
    CLinkedList < COMMANDENTRY >::CIterator iterator;

    // Find the entry we're looking for.
    for ( iterator = m_CommandList.getBegin (); iterator != m_CommandList.getEnd (); iterator++ )
    {
        // Check to see if this is the command.
        if ( stricmp ( szCommand, iterator->szCommandName ) == 0 )
        {
            // It is, so remove it.
            m_CommandList.remove ( iterator );
        }
    }
}


void CCommands::DeleteAll ( void )
{
    // Delete all the commands
    m_CommandList.removeAllNodes ();

    // Re-register our commands
    CCore::GetSingleton ().RegisterCommands ();
}


COMMANDENTRY* CCommands::Get ( const char* szCommand )
{
    CLinkedList < COMMANDENTRY >::CIterator iterator;

    // Find the entry we're looking for.
    for ( iterator = m_CommandList.getBegin (); iterator != m_CommandList.getEnd (); iterator++ )
    {
        // Check to see if this is the command.
        if ( stricmp ( szCommand, iterator->szCommandName ) == 0 )
        {
            return &*iterator;
        }
    }

    // Couldn't find it
    return NULL;
}
