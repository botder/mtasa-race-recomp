/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        ClientCommands.cpp
*  PURPOSE:     Client commands
*
*****************************************************************************/

#include "StdInc.h"

void COMMAND_DebugPools ( const char* szCmdLine )
{
    int iValue = 0;
    if ( sscanf ( szCmdLine, "%d", &iValue ) == 1 )
    {
        if ( iValue == 0 )
        {
            g_pClientGame->SetDebugPools ( false );
        }
        else if ( iValue == 1 )
        {
            g_pClientGame->SetDebugPools ( true );
        }
    }
    else
    {
        g_pCore->GetConsole ()->Printf ( "dbg_pools = %d", g_pClientGame->GetDebugPools () );
    }
}


void COMMAND_Help ( const char* szCmdLine )
{
    g_pCore->GetConsole ()->Print ( "-----\n"
                                    "load <mod> <arguments...>\n"
                                    "unload\n"
                                    "exit/quit\n"
                                    "ver\n"
                                    "time\n"
                                    "clear\n"
                                    "disconnect\n"
                                    "server\n"
                                    "say <text>\n"
                                    "msg/pm <nick> <text>\n"
                                    "slap <nick>\n"
                                    "nick <nick>\n"
                                    "ignore <nick>\n"
                                    "kill\n"
                                    "vote map <map>\n"
                                    "maps/races\n"
                                    "dbg_pools\n"
                                    "rcon <command> <arguments...>\n"
                                    "rcon_login <password>\n"
                                    "-----\n" );
}


void COMMAND_Disconnect ( const char* szCmdLine )
{
    g_pCore->GetModManager ()->RequestUnload ();
}


void COMMAND_Server ( const char* szCmdLine )
{
    if ( g_pClientGame->IsGameStarted () )
    {
        g_pCore->GetConsole ()->Printf ( "********\nNick: %s\nHost: %s\nPort: %u\n********", g_pClientGame->GetNick (), g_pClientGame->GetHost (), g_pClientGame->GetPort () );
    }
    else
    {
        g_pCore->GetConsole ()->Print ( "server: Game is not started" );
    }
}


void COMMAND_Say ( const char* szCmdLine )
{
    if ( g_pClientGame )
    {
        CClientPlayer* pLocalPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
        if ( pLocalPlayer )
        {
            if ( !pLocalPlayer->IsMuted () )
            {
                unsigned short usLength = static_cast < unsigned short > ( strlen ( szCmdLine ) );
                if ( usLength > 0 && usLength <= 96 )
                {
                    // Is it a command, but not "/me"?
                    if ( *szCmdLine == '/' && strnicmp ( szCmdLine, "/me ", 4 ) != 0 )
                    {
                        g_pCore->GetCommands ()->Execute ( ++szCmdLine );
                        return;
                    }

                    NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                    if ( pBitStream )
                    {
                        pBitStream->Write ( usLength );
                        pBitStream->Write ( szCmdLine, usLength );

                        g_pNet->SendPacket ( PACKET_ID_PLAYER_SAY, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
                        g_pNet->DeallocateNetBitStream ( pBitStream );
                    }
                }
                else if ( usLength > 96 )
                {
                    g_pCore->GetConsole ()->Echo ( "say: message too long" );
                }
            }
            else
            {
                g_pCore->GetConsole ()->Echo ( "say: you are muted" );
            }
        }
    }
    else
    {
        g_pCore->GetConsole ()->Echo ( "say: you must be connected first" );
    }
}


void COMMAND_PrivateMessage ( const char* szCmdLine )
{
    if ( g_pClientGame )
    {
        char* szTemp = new char [ strlen ( szCmdLine ) + 1 ];
        strcpy ( szTemp, szCmdLine );

        char* szNick = strtok ( szTemp, " " );
        char* szMessage = strtok ( NULL, "\0" );
        if ( szNick && szMessage && strlen ( szNick ) > 0 )
        {
            if ( g_pClientGame->GetManager ()->GetPlayerManager ()->GetLocalPlayer () )
            {
                CClientPlayer* pPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( szNick, false );
                if ( pPlayer )
                {
                    if ( !pPlayer->IsLocalPlayer () )
                    {
                        size_t sizeMessage = strlen ( szMessage );
                        if ( sizeMessage <= 96 )
                        {
                            NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                            if ( pBitStream )
                            {
                                pBitStream->Write ( static_cast < unsigned char > ( pPlayer->GetID () ) );
                                pBitStream->Write ( static_cast < unsigned char > ( sizeMessage ) );
                                pBitStream->Write ( szMessage, sizeMessage );

                                g_pNet->SendPacket ( PACKET_ID_PRIVATE_MESSAGE, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
                                g_pNet->DeallocateNetBitStream ( pBitStream );

                                g_pCore->ChatPrintf ( "* PM sent to %s: %s", pPlayer->GetNick (), szMessage );
                            }
                        }
                        else
                        {
                            g_pCore->ChatEcho ( "* Message is too long" );
                        }
                    }
                    else
                    {
                        g_pCore->ChatEcho ( "* You can't PM yourself" );
                    }
                }
                else
                {
                    g_pCore->ChatEcho ( "* Player doesn't exist" );
                }
            }
        }
        else
        {
            g_pCore->ChatEcho ( "* Syntax is 'msg nick message'" );
        }

        delete [] szTemp;
    }
}


void COMMAND_Slap ( const char* szCmdLine )
{
    if ( g_pClientGame )
    {
        if ( strlen ( szCmdLine ) > 0 )
        {
            char szBuffer [ 256 ];
            _snprintf ( szBuffer, 256, "/me slaps %s around a bit with a large trout", szCmdLine );
            COMMAND_Say ( szBuffer );
        }
        else
        {
            g_pCore->ChatEcho ( "* Syntax is 'slap nick'" );
        }
    }
}


void COMMAND_Nick ( const char* szCmdLine )
{
    if ( g_pClientGame )
    {
        size_t sizeNick = strlen ( szCmdLine );
        if ( sizeNick > 0 )
        {
            if ( sizeNick <= 16 )
            {
                char szNick [ 25 ];
                strcpy ( szNick, szCmdLine );

                // These would look like a command or a server message
                if ( szNick [ 0 ] == '*' )
                {
                    szNick [ 0 ] = '_';
                }
                else if ( szNick [ 0 ] == '<' )
                {
                    szNick [ 0 ] = '_';
                }

                for ( unsigned int i = 0; i < strlen ( szNick ); i++ )
                {
                    if ( szNick [ i ] == ' ' )
                    {
                        szNick [ i ] = '_';
                    }
                }

                StripUnprintable ( szNick, '_' );

                if ( !g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( szNick, false ) )
                {
                    NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                    if ( pBitStream )
                    {
                        pBitStream->Write ( static_cast < unsigned char > ( sizeNick ) );
                        pBitStream->Write ( szNick, sizeNick );

                        g_pNet->SendPacket ( PACKET_ID_PLAYER_CHANGE_NICK, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
                        g_pNet->DeallocateNetBitStream ( pBitStream );

                        g_pCore->SaveNick ( szNick );
                    }
                }
                else
                {
                    CClientPlayer* pLocalPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
                    if ( pLocalPlayer )
                    {
                        const char* szLocalNick = pLocalPlayer->GetNick ();
                        if ( szLocalNick && stricmp ( szLocalNick, szCmdLine ) == 0 )
                        {
                            g_pCore->ChatPrintf ( "* Your nick is already %s", szLocalNick );
                            return;
                        }
                    }

                    g_pCore->ChatEcho ( "* Nick is already in use" );
                }
            }
            else
            {
                g_pCore->ChatEcho ( "* Nick is too long (max 16 chars)" );
            }
        }
        else
        {
            g_pCore->ChatEcho ( "* Nick is too short" );
        }
    }
}


void COMMAND_Kill ( const char* szCmdLine )
{
    if ( g_pClientGame )
    {
        CClientPlayer* pLocalPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
        if ( pLocalPlayer )
        {
            CClientPlayerModel* pModel = pLocalPlayer->GetModel ();
            if ( pModel )
            {
                pModel->SetHealth ( 0.0f );
                g_pClientGame->GetRace ()->SetDead ( true );
            }
        }
    }
}


void COMMAND_Vote ( const char* szCmdLine )
{
    size_t sizeLength = strlen ( szCmdLine );
    if ( sizeLength >= 1 && sizeLength <= 128 )
    {
        NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
        if ( pBitStream )
        {
            pBitStream->Write ( szCmdLine, sizeLength );

            g_pNet->SendPacket ( PACKET_ID_VOTE_REQUEST, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
            g_pNet->DeallocateNetBitStream ( pBitStream );
        }
    }
    else
    {
        g_pCore->GetConsole ()->Echo ( "vote: invalid arguments" );
    }
}


void COMMAND_Rcon ( const char* szCmdLine )
{
    if ( g_pClientGame )
    {
        if ( strlen ( szCmdLine ) > 0 )
        {
            g_pClientGame->GetAdmin ()->SendCommand ( szCmdLine );
        }
        else
        {
            g_pCore->GetConsole ()->Echo ( "Syntax: rcon <command> <parameters>" );
        }
    }
    else
    {
        g_pCore->GetConsole ()->Echo ( "rcon: you must be ingame first" );
    }
}


void COMMAND_RconLogin ( const char* szCmdLine )
{
    if ( g_pClientGame )
    {
        if ( strlen ( szCmdLine ) > 0 )
        {
            g_pClientGame->GetAdmin ()->SendLogin ( szCmdLine );
        }
        else
        {
            g_pCore->GetConsole ()->Echo ( "Syntax: rcon_login <password>" );
        }
    }
    else
    {
        g_pCore->GetConsole ()->Echo ( "rcon_login: you must be ingame first" );
    }
}


void COMMAND_Races ( const char* szCmdLine )
{
    CRaceList* pRaceList = g_pClientGame->GetRaceList ();

    std::string strBuffer = "*** RACELIST BEGIN *** \n";

    list < char* > ::const_iterator iter = pRaceList->IterBegin ();
    for ( ; iter != pRaceList->IterEnd (); iter++ )
    {
        strBuffer.append ( *iter );
        strBuffer.append ( "\n" );
    }

    strBuffer.append ( "*** RACELIST END ***" );

    if ( strBuffer.size () > 4000 )
    {
        strBuffer.resize ( 4000 );
    }

    g_pCore->GetConsole ()->Echo ( strBuffer.c_str () );
}


void COMMAND_Ignore ( const char* szCmdLine )
{
    if ( g_pClientGame )
    {
        char* szTemp = new char [ strlen ( szCmdLine ) + 1 ];
        strcpy ( szTemp, szCmdLine );

        char* szNick = strtok ( szTemp, " " );
        if ( szNick && strlen ( szNick ) > 0 )
        {
            if ( g_pClientGame->GetManager ()->GetPlayerManager ()->GetLocalPlayer () )
            {
                CClientPlayer* pPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( szNick, false );
                if ( pPlayer )
                {
                    if ( !pPlayer->IsLocalPlayer () )
                    {
                        const char* szPlayerNick = pPlayer->GetNick ();
                        if ( g_pClientGame->GetIgnoreList ()->Exists ( pPlayer ) )
                        {
                            g_pClientGame->GetIgnoreList ()->Remove ( pPlayer );
                            g_pCore->ChatPrintf ( "* %s removed from your ignore list", szPlayerNick );
                        }
                        else
                        {
                            g_pClientGame->GetIgnoreList ()->Add ( pPlayer );
                            g_pCore->ChatPrintf ( "* %s added to your ignore list", szPlayerNick );
                        }
                    }
                    else
                    {
                        g_pCore->ChatEcho ( "* You can't ignore yourself" );
                    }
                }
                else
                {
                    g_pCore->ChatEcho ( "* Player doesn't exist" );
                }
            }
        }
        else
        {
            g_pCore->ChatEcho ( "* Syntax is 'ignore name'" );
        }

        delete [] szTemp;
    }
}
