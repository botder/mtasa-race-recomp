/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CConsoleCommands.cpp
*  PURPOSE:     Console and RCON commands
*
*****************************************************************************/

#include "StdInc.h"
#include "CConsoleCommands.h"
#include "CGame.h"
#include "CRace.h"
#include "CRemoteAdmin.h"
#include "CRemoteAdminSessions.h"
#include "packets/CAdminChatPacket.h"
#include "packets/CPacket53.h"
#include "packets/CPacket54.h"
#include "packets/CPacket55.h"
#include "packets/CPacket56.h"
#include "packets/CPacket60.h"
#include "packets/CPacket64.h"

void CConsoleCommands::Announce ( const char* szText )
{
    if ( m_pPlayerManager )
    {
        m_pPlayerManager->BroadcastOnlyJoined ( CAdminChatPacket ( 1, szText ) );
    }
}


void CConsoleCommands::SendText ( CPlayer* pPlayer, const char* szText )
{
    if ( pPlayer )
    {
        pPlayer->Send ( CAdminChatPacket ( 0, szText ) );
    }
}


void CConsoleCommands::Ban ( CPlayer* pAdmin, CPlayer* pPlayer, bool bConsole )
{
    if ( ( pAdmin && pPlayer ) || ( bConsole && pPlayer ) )
    {
        if ( !bConsole )
        {
            m_pPlayerManager->Broadcast ( CPacket55 ( pAdmin->GetID (), pPlayer->GetID () ) );
        }
        else
        {
            m_pPlayerManager->Broadcast ( CPacket55 ( 0xFF, pPlayer->GetID () ) );
        }

        if ( m_pRemoteAdmin && pPlayer->IsJoined () )
        {
            m_pRemoteAdmin->NotifyQuit ( pPlayer->GetID (), 2 );
        }

        char szIP [256] = "";
        pPlayer->GetSourceIP ( szIP );
        RemoveUnprintable ( szIP );
        g_pNetServer->AddBan ( szIP );

        if ( pPlayer->IsJoined () )
        {
            m_pRace->RemovePlayer ( pPlayer );
        }
        pPlayer->DestroyVehicle ();
        delete pPlayer;
    }
}


void CConsoleCommands::Mute ( CPlayer* pAdmin, CPlayer* pPlayer, bool bMute, bool bConsole )
{
    if ( ( pAdmin && pPlayer ) || ( bConsole && pPlayer ) )
    {
        if ( !bConsole )
        {
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket56 ( pAdmin->GetID (), pPlayer->GetID (), bMute ) );
            if ( m_pRemoteAdmin )
            {
                m_pRemoteAdmin->NotifyMute ( pPlayer->GetID (), pAdmin->GetID (), bMute );
            }
        }
        else
        {
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket56 ( 0xFF, pPlayer->GetID (), bMute ) );
            if ( m_pRemoteAdmin )
            {
                m_pRemoteAdmin->NotifyMute ( pPlayer->GetID (), 0xFF, bMute );
            }
        }
        pPlayer->SetMuted ( bMute );
    }
}


void CConsoleCommands::Freeze ( CPlayer* pAdmin, CPlayer* pPlayer, bool bFreeze, bool bConsole )
{
    if ( pPlayer && pPlayer->GetVehicle () && ( pAdmin || bConsole ) )
    {
        if ( !bConsole )
        {
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket64 ( pAdmin->GetID (), pPlayer->GetID (), bFreeze ) );
            if ( m_pRemoteAdmin )
            {
                m_pRemoteAdmin->NotifyFreeze ( pPlayer->GetID (), pAdmin->GetID (), bFreeze );
            }
        }
        else
        {
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket64 ( 0xFF, pPlayer->GetID (), bFreeze ) );
            if ( m_pRemoteAdmin )
            {
                m_pRemoteAdmin->NotifyFreeze ( pPlayer->GetID (), 0xFF, bFreeze );
            }
        }
        pPlayer->GetVehicle ()->SetFrozen ( bFreeze );
    }
}


void CConsoleCommands::CommandBan ( CPlayer* pPlayer, char* szName, bool bConsole )
{
    if ( pPlayer || bConsole )
    {
        const char* szAdmin;
        if ( bConsole )
        {
            szAdmin = "Console";
        }
        else
        {
            szAdmin = pPlayer->GetNick ();
        }

        if ( !szName )
        {
            if ( bConsole )
            {
                CLogger::LogPrintf ( "SYNTAX: ban <name/ID> : (string)\n" );
            }
            else
            {
                CLogger::LogPrintf ( "BAN: Invalid use of ban command by '%s'\n", szAdmin );
                SendText ( pPlayer, "Syntax: ban <name/ID> : (string)" );
            }
        }
        else
        {
            unsigned char ucID = m_pPlayerManager->Find ( szName );
            if ( ucID != 0xFF )
            {
                CPlayer* pTarget = m_pPlayerManager->Get ( ucID );
                if ( pTarget )
                {
                    const char* szNick = pTarget->GetNick ();
                    if ( bConsole )
                    {
                        CLogger::LogPrintf ( "BAN: '%s' banned from Server by '%s'\n", szNick, szAdmin );
                        Ban ( NULL, pTarget, true );
                    }
                    else
                    {
                        if ( pTarget->GetAdminLevel () <= pPlayer->GetAdminLevel () )
                        {
                            CLogger::LogPrintf ( "BAN: '%s' banned from Server by '%s'\n", szNick, szAdmin );
                            Ban ( pPlayer, pTarget, false );
                        }
                        else
                        {
                            char szBuffer [256] = "";
                            CLogger::LogPrintf ( "BAN: '%s' attempted to ban '%s'\n", szAdmin, szNick );
                            sprintf ( szBuffer, "Unable to ban %s, they have a higher admin level than you", szNick );
                            SendText ( pPlayer, szBuffer );
                            sprintf ( szBuffer, "%s attempted to ban you", szAdmin );
                            SendText ( pTarget, szBuffer );
                        }
                    }
                }
            }
            else
            {
                if ( bConsole )
                {
                    CLogger::LogPrintf ( "ERROR: Invalid Name/ID\n" );
                }
                else
                {
                    CLogger::LogPrintf ( "BAN: Invalid Name/ID specified by '%s'\n", szAdmin );
                    SendText ( pPlayer, "Error: Invalid Name/ID" );
                }
            }
        }
    }
}


void CConsoleCommands::CommandMute ( CPlayer* pPlayer, char* szName, bool bMute, bool bConsole )
{
    if ( pPlayer || bConsole )
    {
        const char* szAdmin;
        if ( bConsole )
        {
            szAdmin = "Console";
        }
        else
        {
            szAdmin = pPlayer->GetNick ();
        }

        if ( !szName )
        {
            if ( bMute )
            {
                if ( bConsole )
                {
                    CLogger::LogPrintf ( "SYNTAX: mute <name/ID> : (string)\n" );
                }
                else
                {
                    CLogger::LogPrintf ( "MUTE: Invalid use of mute command by '%s'\n", szAdmin );
                    SendText ( pPlayer, "Syntax: mute <name/ID> : (string)" );
                }
            }
            else
            {
                if ( bConsole )
                {
                    CLogger::LogPrintf ( "SYNTAX: unmute <name/ID> : (string)\n" );
                }
                else
                {
                    CLogger::LogPrintf ( "UNMUTE: Invalid use of unmute command by '%s'\n", szAdmin );
                    SendText ( pPlayer, "Syntax: unmute <name/ID> : (string)" );
                }
            }
        }
        else
        {
            unsigned char ucID = m_pPlayerManager->Find ( szName );
            if ( ucID != 0xFF )
            {
                CPlayer* pTarget = m_pPlayerManager->Get ( ucID );
                const char* szNick = pTarget->GetNick ();
                if ( bMute )
                {
                    if ( !pTarget->IsMuted () )
                    {
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "MUTE: '%s' muted by '%s'\n", szNick, szAdmin );
                            Mute ( NULL, pTarget, bMute, true );
                        }
                        else
                        {
                            if ( pTarget->GetAdminLevel () <= pPlayer->GetAdminLevel () )
                            {
                                CLogger::LogPrintf ( "MUTE: '%s' muted by '%s'\n", szNick, szAdmin );
                                Mute ( pPlayer, pTarget, bMute, false );
                            }
                            else
                            {
                                char szBuffer [256] = "";
                                CLogger::LogPrintf ( "MUTE: '%s' attempted to mute '%s'\n", szAdmin, szNick );
                                sprintf ( szBuffer, "Unable to mute %s, they have a higher admin level than you", szNick );
                                SendText ( pPlayer, szBuffer );
                                sprintf ( szBuffer, "%s attempted to mute you", szAdmin );
                                SendText ( pTarget, szBuffer );
                            }
                        }
                    }
                    else
                    {
                        char szBuffer [256] = "";
                        sprintf ( szBuffer, "%s is already muted", szNick );
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "MUTE: '%s' is already muted\n", szNick );
                        }
                        else
                        {
                            SendText ( pPlayer, szBuffer );
                        }
                    }
                }
                else
                {
                    if ( pTarget->IsMuted () )
                    {
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "UNMUTE: '%s' unmuted by '%s'\n", szNick, szAdmin );
                            Mute ( NULL, pTarget, false, true );
                        }
                        else
                        {
                            if ( pTarget->GetAdminLevel () <= pPlayer->GetAdminLevel () )
                            {
                                CLogger::LogPrintf ( "UNMUTE: '%s' unmuted by '%s'\n", szNick, szAdmin );
                                Mute ( pPlayer, pTarget, false, false );
                            }
                            else
                            {
                                char szBuffer [256] = "";
                                CLogger::LogPrintf ( "UNMUTE: '%s' attempted to unmute '%s'\n", szAdmin, szNick );
                                sprintf ( szBuffer, "Unable to unmute %s, they have a higher admin level than you", szNick );
                                SendText ( pPlayer, szBuffer );
                                sprintf ( szBuffer, "%s attempted to unmute you", szAdmin );
                                SendText ( pTarget, szBuffer );
                            }
                        }
                    }
                    else
                    {
                        char szBuffer [256] = "";
                        sprintf ( szBuffer, "%s is not muted", szNick );
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "UNMUTE: '%s' is not muted\n", szNick );
                        }
                        else
                        {
                            SendText ( pPlayer, szBuffer );
                        }
                    }
                }
            }
            else
            {
                if ( bMute )
                {
                    if ( bConsole )
                    {
                        CLogger::LogPrintf ( "ERROR: Invalid Name/ID\n" );
                    }
                    else
                    {
                        CLogger::LogPrintf ( "MUTE: Invalid Name/ID specified by '%s'\n", szAdmin );
                        SendText ( pPlayer, "Error: Invalid Name/ID" );
                    }
                }
                else
                {
                    if ( bConsole )
                    {
                        CLogger::LogPrint ( "ERROR: Invalid Name/ID\n" );
                    }
                    else
                    {
                        CLogger::LogPrintf ( "UNMUTE: Invalid Name/ID specified by '%s'\n", szAdmin );
                        SendText ( pPlayer, "Error: Invalid Name/ID" );
                    }
                }
            }
        }
    }
}


void CConsoleCommands::CommandFreeze ( CPlayer* pPlayer, char* szName, bool bFreeze, bool bConsole )
{
    if ( pPlayer || bConsole )
    {
        const char* szAdmin;
        if ( bConsole )
        {
            szAdmin = "Console";
        }
        else
        {
            szAdmin = pPlayer->GetNick ();
        }

        if ( !szName )
        {
            if ( bFreeze )
            {
                if ( bConsole )
                {
                    CLogger::LogPrintf ( "SYNTAX: freeze <name/ID> : (string)\n" );
                }
                else
                {
                    CLogger::LogPrintf ( "FREEZE: Invalid use of freeze command by '%s'\n", szAdmin );
                    SendText ( pPlayer, "Syntax: freeze <name/ID> : (string)" );
                }
            }
            else
            {
                if ( bConsole )
                {
                    CLogger::LogPrintf ( "SYNTAX: unfreeze <name/ID> : (string)\n" );
                }
                else
                {
                    CLogger::LogPrintf ( "UNFREEZE: Invalid use of unfreeze command by '%s'\n", szAdmin );
                    SendText ( pPlayer, "Syntax: unfreeze <name/ID> : (string)" );
                }
            }
        }
        else
        {
            unsigned char ucID = m_pPlayerManager->Find ( szName );
            if ( ucID != 0xFF )
            {
                CPlayer* pTarget = m_pPlayerManager->Get ( ucID );
                const char* szNick = pTarget->GetNick ();
                if ( bFreeze )
                {
                    if ( !pTarget->GetVehicle ()->IsFrozen () )
                    {
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "FREEZE: '%s' frozen by '%s'\n", szNick, szAdmin );
                            Freeze ( NULL, pTarget, bFreeze, true );
                        }
                        else
                        {
                            if ( pTarget->GetAdminLevel () <= pPlayer->GetAdminLevel () )
                            {
                                CLogger::LogPrintf ( "FREEZE: '%s' frozen by '%s'\n", szNick, szAdmin );
                                Freeze ( pPlayer, pTarget, bFreeze, false );
                            }
                            else
                            {
                                char szBuffer [256] = "";
                                CLogger::LogPrintf ( "FREEZE: '%s' attempted to freeze '%s'\n", szAdmin, szNick );
                                sprintf ( szBuffer, "Unable to freeze %s, they have a higher admin level than you", szNick );
                                SendText ( pPlayer, szBuffer );
                                sprintf ( szBuffer, "%s attempted to freeze you", szAdmin );
                                SendText ( pTarget, szBuffer );
                            }
                        }
                    }
                    else
                    {
                        char szBuffer [256] = "";
                        sprintf ( szBuffer, "%s is already frozen", szNick );
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "FREEZE: '%s' is already frozen\n", szNick );
                        }
                        else
                        {
                            SendText ( pPlayer, szBuffer );
                        }
                    }
                }
                else
                {
                    if ( pTarget->GetVehicle ()->IsFrozen () == true )
                    {
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "UNFREEZE: '%s' unfrozen by '%s'\n", szNick, szAdmin );
                            Freeze ( NULL, pTarget, false, true );
                        }
                        else
                        {
                            if ( pTarget->GetAdminLevel () <= pPlayer->GetAdminLevel () )
                            {
                                CLogger::LogPrintf ( "UNFREEZE: '%s' unfrozen by '%s'\n", szNick, szAdmin );
                                Freeze ( pPlayer, pTarget, false, false );
                            }
                            else
                            {
                                char szBuffer [256] = "";
                                CLogger::LogPrintf ( "UNFREEZE: '%s' attempted to unfreeze '%s'\n", szAdmin, szNick );
                                sprintf ( szBuffer, "Unable to unfreeze %s, they have a higher admin level than you", szNick );
                                SendText ( pPlayer, szBuffer );
                                sprintf ( szBuffer, "%s attempted to unfreeze you", szAdmin );
                                SendText ( pTarget, szBuffer );
                            }
                        }
                    }
                    else
                    {
                        char szBuffer [256] = "";
                        sprintf ( szBuffer, "%s is not frozen", szNick );
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "UNFREEZE: '%s' is not frozen\n", szNick );
                        }
                        else
                        {
                            SendText ( pPlayer, szBuffer );
                        }
                    }
                }
            }
            else
            {
                if ( bFreeze )
                {
                    if ( bConsole )
                    {
                        CLogger::LogPrintf ( "ERROR: Invalid Name/ID\n" );
                    }
                    else
                    {
                        CLogger::LogPrintf ( "FREEZE: Invalid Name/ID specified by '%s'\n", szAdmin );
                        SendText ( pPlayer, "Error: Invalid Name/ID" );
                    }
                }
                else
                {
                    if ( bConsole )
                    {
                        CLogger::LogPrintf ( "ERROR: Invalid Name/ID\n" );
                    }
                    else
                    {
                        CLogger::LogPrintf ( "UNFREEZE: Invalid Name/ID specified by '%s'\n", szAdmin );
                        SendText ( pPlayer, "Error: Invalid Name/ID" );
                    }
                }
            }
        }
    }
}


bool CConsoleCommands::CommandUnban ( CPlayer* pPlayer, char* szText, bool bConsole )
{
    if ( szText )
    {
        strtok ( szText, " " );
        char* szArgument = strtok ( NULL, " " );
        if ( !szArgument )
        {
            return false;
        }
        char szTemp [256] = "";
        strncpy ( szTemp, szArgument, 255 );

        char* szIP1 = strtok ( szTemp, "." );
        char* szIP2 = strtok ( NULL, "." );
        char* szIP3 = strtok ( NULL, "." );
        char* szIP4 = strtok ( NULL, "." );
        if ( !szIP1 || !szIP2 || !szIP3 || !szIP4 )
        {
            return false;
        }

        char szNumbers [255] = "1234567890\n\0";
        if ( szIP1 [0] != '*' )
        {
            if ( strspn ( szIP1, szNumbers ) != strlen ( szIP1 ) )
            {
                return false;
            }
            if ( atoi ( szIP1 ) > 255 || atoi ( szIP1 ) < 0 )
            {
                return false;
            }
        }
        if ( szIP2 [0] != '*' )
        {
            if ( strspn ( szIP2, szNumbers ) != strlen ( szIP2 ) )
            {
                return false;
            }
            if ( atoi ( szIP2 ) > 255 || atoi ( szIP2 ) < 0 )
            {
                return false;
            }
        }
        if ( szIP3 [0] != '*' )
        {
            if ( strspn ( szIP3, szNumbers ) != strlen ( szIP3 ) )
            {
                return false;
            }
            if ( atoi ( szIP3 ) > 255 || atoi ( szIP3 ) < 0 )
            {
                return false;
            }
        }
        if ( szIP4 [0] != '*' )
        {
            if ( strspn ( szIP4, szNumbers ) != strlen ( szIP4 ) )
            {
                return false;
            }
            if ( atoi ( szIP4 ) > 255 || atoi ( szIP4 ) < 0 )
            {
                return false;
            }
        }

        char szIP [256] = "";
        sprintf ( szIP, "%s.%s.%s.%s", szIP1, szIP2, szIP3, szIP4 );
        if ( g_pNetServer->IsBanned ( szIP ) )
        {
            if ( bConsole )
            {
                CLogger::LogPrintf ( "UNBAN: '%s' unbanned from server by Console\n", szIP );
                g_pNetServer->RemoveBan ( szIP );
                return true;
            }
            else if ( pPlayer )
            {
                char szBuffer [256] = "";
                sprintf ( szBuffer, "%s unbanned successfully", szIP );
                SendText ( pPlayer, szBuffer );
                CLogger::LogPrintf ( "UNBAN: '%s' unbanned from server by %s\n", szIP, pPlayer->GetNick () );
                g_pNetServer->RemoveBan ( szIP );
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            if ( bConsole )
            {
                CLogger::LogPrintf ( "UNBAN: %s is not banned\n", szIP );
            }
            else if ( pPlayer )
            {
                char szBuffer [256] = "";
                sprintf ( szBuffer, "%s is not banned", szIP );
                SendText ( pPlayer, szBuffer );
            }
        }
    }
    return true;
}


void CConsoleCommands::Kick ( CPlayer* pAdmin, CPlayer* pPlayer, bool bConsole, const char* szReason )
{
    if ( ( pAdmin && pPlayer ) || ( bConsole && pPlayer ) )
    {
        if ( !bConsole )
        {
            m_pPlayerManager->Broadcast ( CPacket54 ( pAdmin->GetID (), pPlayer->GetID (), szReason ) );
        }
        else
        {
            m_pPlayerManager->Broadcast ( CPacket54 ( 0xFF, pPlayer->GetID (), szReason ) );
        }

        if ( m_pRemoteAdmin && pPlayer->IsJoined () )
        {
            m_pRemoteAdmin->NotifyQuit ( pPlayer->GetID (), 1 );
        }

        if ( pPlayer->IsJoined () )
        {
            m_pRace->RemovePlayer ( pPlayer );
        }
        pPlayer->DestroyVehicle ();
        delete pPlayer;
    }
}


void CConsoleCommands::GetAdminLevel ( const char* szName, const char* szPassword, char* szLevel )
{
    CConfigFile* pConfig = new CConfigFile ( "mtaserver.conf" );
    strcpy ( szLevel, "0" );

    for ( int i = 1; i <= pConfig->GetCount ( "Admin" ); i++ )
    {
        char szBuffer [256] = "";
        if ( pConfig->GetArgumentCount ( "Admin", i ) )
        {
            pConfig->GetValue ( "Admin", szBuffer, i );
            char* szAdminName = strtok ( szBuffer, " " );
            char* szAdminPassword = strtok ( NULL, " " );
            char* szAdminLevel = strtok ( NULL, " " );
            if ( szAdminName && szAdminPassword && szAdminLevel )
            {
                if ( strcmp ( szAdminName, szName ) == 0 && strcmp ( szAdminPassword, szPassword ) == 0 )
                {
                    strcpy ( szLevel, szAdminLevel );
                }
            }
        }
    }

    delete pConfig;
}


void CConsoleCommands::CommandKick ( CPlayer* pPlayer, char* szName, bool bConsole )
{
    if ( pPlayer || bConsole )
    {
        const char* szAdmin;
        if ( bConsole )
        {
            szAdmin = "Console";
        }
        else
        {
            szAdmin = pPlayer->GetNick ();
        }

        if ( !szName )
        {
            if ( bConsole )
            {
                CLogger::LogPrintf ( "SYNTAX: kick <name/ID> : (string)\n" );
            }
            else
            {
                CLogger::LogPrintf ( "KICK: Invalid use of kick command by '%s'\n", szAdmin );
                SendText ( pPlayer, "Syntax: kick <name/ID> : (string)" );
            }
        }
        else
        {
            unsigned char ucID = m_pPlayerManager->Find ( szName );
            if ( ucID != 0xFF )
            {
                CPlayer* pTarget = m_pPlayerManager->Get ( ucID );
                if ( pTarget )
                {
                    const char* szNick = pTarget->GetNick ();
                    if ( bConsole )
                    {
                        CLogger::LogPrintf ( "KICK: '%s' kicked from Server by '%s'\n", szNick, szAdmin );
                        Kick ( NULL, pTarget, true, NULL );
                    }
                    else
                    {
                        if ( pTarget->GetAdminLevel () <= pPlayer->GetAdminLevel () )
                        {
                            CLogger::LogPrintf ( "KICK: '%s' kicked from Server by '%s'\n", szNick, szAdmin );
                            Kick ( pPlayer, pTarget, false, NULL );
                        }
                        else
                        {
                            char szBuffer [256] = "";
                            CLogger::LogPrintf ( "KICK: '%s' attempted to kick '%s'\n", szAdmin, szNick );
                            sprintf ( szBuffer, "Unable to kick %s, they have a higher admin level than you", szNick );
                            SendText ( pPlayer, szBuffer );
                            sprintf ( szBuffer, "%s attempted to kick you", szAdmin );
                            SendText ( pTarget, szBuffer );
                        }
                    }
                }
            }
            else
            {
                if ( bConsole )
                {
                    CLogger::LogPrintf ( "ERROR: Invalid Name/ID\n" );
                }
                else
                {
                    CLogger::LogPrintf ( "KICK: Invalid Name/ID specified by '%s'\n", szAdmin );
                    SendText ( pPlayer, "Error: Invalid Name/ID" );
                }
            }
        }
    }
}


void CConsoleCommands::CommandStartRace ( CPlayer* pPlayer, char* szText, bool bConsole )
{
    if ( pPlayer || bConsole )
    {
        const char* szAdmin;
        if ( bConsole )
        {
            szAdmin = "Console";
        }
        else
        {
            szAdmin = pPlayer->GetNick ();
        }

        char szMap [256] = "";
        int iWord = 1;
        strtok ( szText, " " );
        char* szWord = strtok ( NULL, " " );
        while ( szWord )
        {
            if ( iWord == 1 )
            {
                strcat ( szMap, szWord );
                iWord++;
            }
            else
            {
                char szTemp [256] = "";
                sprintf ( szTemp, " %s", szWord );
                strcat ( szMap, szTemp );
            }
            szWord = strtok ( NULL, " " );
        }

        if ( szMap [0] == 0 )
        {
            if ( bConsole )
            {
                CLogger::LogPrintf ( "SYNTAX: startrace <race name> : (string)\n" );
            }
            else
            {
                CLogger::LogPrintf ( "MAPS: Invalid use of startrace command by '%s'\n", szAdmin );
                SendText ( pPlayer, "Syntax: startrace <race name> : (string)" );
            }
        }
        else if ( m_pRace && m_pMapList )
        {
            CMapListItem* pItem = m_pMapList->Get ( szMap );
            if ( pItem )
            {
                m_pRace->Stop ( false );
                m_pGame->CancelMapCountdown ();
                if ( m_pPlayerManager->Count () > 0 )
                {
                    if ( m_pRace->Start ( szMap ) )
                    {
                        CLogger::LogPrintf ( "MAPS: '%s' started Race '%s'\n", szAdmin, szMap );
                        char szBuffer [256] = "";
                        sprintf ( szBuffer, "* %s started Race '%s'", szAdmin, szMap );
                        Announce ( szBuffer );
                        if ( m_pRemoteAdmin )
                        {
                            m_pRemoteAdmin->NotifyMap ( pItem->m_uiIndex, 0, true, -1 );
                        }
                    }
                    else
                    {
                        if ( bConsole )
                        {
                            CLogger::LogPrintf ( "ERROR: Invalid Race Name\n" );
                        }
                        else
                        {
                            CLogger::LogPrintf ( "MAPS: Invalid Race Name specified by '%s'\n", szAdmin );
                            SendText ( pPlayer, "Error: Invalid Race Name" );
                        }
                    }
                }
                else
                {
                    if ( bConsole )
                    {
                        CLogger::LogPrintf ( "ERROR: Invalid Race Name\n" );
                    }
                    else
                    {
                        CLogger::LogPrintf ( "MAPS: Invalid Race Name specified by '%s'\n", szAdmin );
                        SendText ( pPlayer, "Error: Invalid Race Name" );
                    }
                }
            }
            else
            {
                if ( bConsole )
                {
                    CLogger::LogPrintf ( "ERROR: Invalid Race Name\n" );
                }
                else
                {
                    CLogger::LogPrintf ( "MAPS: Invalid Race Name specified by '%s'\n", szAdmin );
                    SendText ( pPlayer, "Error: Invalid Race Name" );
                }
            }
        }
    }
}


void CConsoleCommands::Login ( CPlayer* pPlayer, const char* szPassword )
{
    if ( pPlayer )
    {
        const char* szNick = pPlayer->GetNick ();
        char szLevel [256] = "";
        GetAdminLevel ( szNick, szPassword, szLevel );
        if ( pPlayer->GetAdminLevel () == 0 )
        {
            if ( strcmp ( szLevel, "0" ) != 0 )
            {
                int iLevel = atoi ( szLevel );
                if ( iLevel <= 5 && iLevel >= 0 )
                {
                    CLogger::LogPrintf ( "ADMINLOGIN: %s logged in as an admin. (Admin level: %d)\n", szNick, iLevel );
                    m_pPlayerManager->BroadcastOnlyJoined ( CPacket53 ( pPlayer->GetID (), 0, iLevel ) );
                    pPlayer->SetAdminLevel ( iLevel );
                    if ( m_pRemoteAdmin )
                    {
                        m_pRemoteAdmin->NotifyLogin ( pPlayer->GetID (), iLevel, 0 );
                    }
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINLOGIN: '%s' failed to login to admin. (Admin level should be between %d and %d!)\n", pPlayer->GetNick (), 0, 5 );
                }
            }
            else
            {
                if ( pPlayer->GetLoginAttempts () < 3 )
                {
                    CLogger::LogPrintf ( "ADMINLOGIN: '%s' failed to login to admin. (Password used: %s)\n", szNick, szPassword );
                    pPlayer->Send ( CPacket53 ( pPlayer->GetID (), 1, 0 ) );
                    pPlayer->SetLoginAttempts ( pPlayer->GetLoginAttempts () + 1 );
                    if ( m_pRemoteAdmin )
                    {
                        m_pRemoteAdmin->NotifyLogin ( pPlayer->GetID (), -1, 1 );
                    }
                }
                else
                {
                    CLogger::LogPrintf ( "BAN: '%s' failed to login to admin. (Password used: %s)\n", szNick, szPassword );
                    char szBuffer [256] = "";
                    sprintf ( szBuffer, "%s banned from the Server for too many RCON login attempts", szNick );
                    m_pPlayerManager->BroadcastOnlyJoined ( CAdminChatPacket ( 1, szBuffer ) );
                    Ban ( NULL, pPlayer, true );
                }
            }
        }
        else
        {
            CLogger::LogPrintf ( "ADMINLOGIN: '%s' is already logged into admin (Admin level: %d)\n", szNick, pPlayer->GetAdminLevel () );
            pPlayer->Send ( CPacket53 ( pPlayer->GetID (), 2, pPlayer->GetAdminLevel () ) );
            if ( m_pRemoteAdmin )
            {
                m_pRemoteAdmin->NotifyLogin ( pPlayer->GetID (), -1, 2 );
            }
        }
    }
}


int CConsoleCommands::GetLevel ( const char* szName )
{
    int iLevel = 0;
    list < SConsoleCommand* > ::iterator iter = m_Commands.begin ();
    for ( ; iter != m_Commands.end (); iter++ )
    {
        if ( strcmp ( (*iter)->szName, szName ) == 0 )
        {
            iLevel = (*iter)->iLevel;
        }
    }
    return iLevel;
}


void CConsoleCommands::Process ( CPlayer* pPlayer, char* szText, bool bConsole )
{
    if ( pPlayer || bConsole )
    {
        char szFullText [256] = "";
        strcpy ( szFullText, szText );

        int iLevel;
        const char* szAdmin;
        if ( bConsole )
        {
            iLevel = 5;
            szAdmin = "Console";
        }
        else
        {
            iLevel = pPlayer->GetAdminLevel ();
            szAdmin = pPlayer->GetNick ();
        }

        if ( iLevel > 0 )
        {
            char* szCommand = strtok ( szText, " " );
            char* szArgument = strtok ( NULL, " " );

            if ( stricmp ( szCommand, "help" ) == 0 )
            {
                char szBuffer [1024];
                sprintf ( szBuffer, "This is a list of the commands available for RCON level %d users.\nThe format is \"<command> <parameters> (<optional parameters>) : (<data type>)\"\n\n", iLevel );
                list < SConsoleCommand* > ::iterator iter = m_Commands.begin ();
                for ( ; iter != m_Commands.end (); iter++ )
                {
                    if ( (*iter)->iLevel <= iLevel && (*iter)->bVisible )
                    {
                        strcat ( szBuffer, (*iter)->szHelp );
                    }
                }

                if ( bConsole )
                {
                    CLogger::LogPrintf ( szBuffer );
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: help command used by '%s'\n", szAdmin );
                    SendText ( pPlayer, szBuffer );
                }
            }
            else if ( stricmp ( szCommand, "say" ) == 0 )
            {
                char szBuffer [255] = "";
                strncpy ( szBuffer, &szFullText [ strlen ( szCommand ) + 1 ], 254 - strlen ( szCommand ) );
                if ( m_pPlayerManager )
                {
                    m_pPlayerManager->BroadcastOnlyJoined ( CPacket60 ( szBuffer, 2 ) );
                }
                if ( m_pRemoteAdmin )
                {
                    m_pRemoteAdmin->Chat ( -1, szBuffer, false );
                }

                if ( bConsole )
                {
                    CLogger::LogPrintf ( "ADMINCHAT: Console: %s\n", szBuffer );
                }
                else if ( pPlayer )
                {
                    CLogger::LogPrintf ( "ADMINCHAT: <RCON> %s: %s\n", pPlayer->GetNick (), szBuffer );
                }
            }
            else if ( stricmp ( szCommand, "players" ) == 0 )
            {
                if ( m_pPlayerManager && bConsole )
                {
                    if ( m_pPlayerManager->Count () == 0 )
                    {
                        CLogger::LogPrintf ( "There are no players in the server\n" );
                    }
                    else
                    {
                        CLogger::LogPrintf ( "Player list: " );
                        list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
                        while ( iter != m_pPlayerManager->IterEnd () )
                        {
                            const char* szNick = (*iter)->GetNick ();
                            if ( szNick )
                            {
                                CLogger::LogPrintfNoStamp ( szNick );
                                iter++;
                                if ( iter != m_pPlayerManager->IterEnd () )
                                {
                                    CLogger::LogPrintfNoStamp ( ", ", szNick );
                                }
                            }
                        }
                        CLogger::LogPrintfNoStamp ( "\n" );
                    }
                }
            }
            else if ( stricmp ( szCommand, "kick" ) == 0 )
            {
                if ( bConsole )
                {
                    CommandKick ( NULL, szArgument, true );
                }
                else if ( pPlayer->GetAdminLevel () >= GetLevel ( "kick" ) )
                {
                    CommandKick ( pPlayer, szArgument, false );
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else if ( stricmp ( szCommand, "ban" ) == 0 )
            {
                if ( bConsole )
                {
                    CommandBan ( NULL, szArgument, true );
                }
                else if ( pPlayer->GetAdminLevel () >= GetLevel ( "ban" ) )
                {
                    CommandBan ( pPlayer, szArgument, false );
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else if ( stricmp ( szCommand, "remote_admins" ) == 0 )
            {
                if ( bConsole || pPlayer->GetAdminLevel () >= GetLevel ( "remote_admins" ) )
                {
                    char szBuffer [256] = "";
                    if ( m_pRemoteAdmin )
                    {
                        int iCount = m_pRemoteAdmin->GetSessions ()->Count ();
                        if ( iCount == 0 )
                        {
                            sprintf ( szBuffer, "There are no Remote Admins logged in on this server" );
                        }
                        else
                        {
                            sprintf ( szBuffer, "Remote Admins connected: " );
                            for ( int i = 0; i < iCount; i++ )
                            {
                                char szName [50] = "";
                                m_pRemoteAdmin->GetName ( i, szName );
                                if ( i != 0 )
                                {
                                    strcat ( szBuffer, ", " );
                                }
                                strcat ( szBuffer, szName );
                            }
                        }
                    }
                    else
                    {
                        sprintf ( szBuffer, "Remote Administration is disabled on this server" );
                    }

                    if ( bConsole )
                    {
                        CLogger::LogPrintf ( "%s\n", szBuffer );
                    }
                    else
                    {
                        CLogger::LogPrintf ( "ADMINRCON: remote_admins command used by '%s'\n", szAdmin );
                        SendText ( pPlayer, szBuffer );
                    }
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else if ( stricmp ( szCommand, "mute" ) == 0 )
            {
                if ( bConsole )
                {
                    CommandMute ( NULL, szArgument, true, true );
                }
                else if ( pPlayer->GetAdminLevel () >= GetLevel ( "mute" ) )
                {
                    CommandMute ( pPlayer, szArgument, true, false );
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else if ( stricmp ( szCommand, "unmute" ) == 0 )
            {
                if ( bConsole )
                {
                    CommandMute ( NULL, szArgument, false, true );
                }
                else if ( pPlayer->GetAdminLevel () >= GetLevel ( "unmute" ) )
                {
                    CommandMute ( pPlayer, szArgument, false, false );
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else if ( stricmp ( szCommand, "freeze" ) == 0 )
            {
                if ( bConsole )
                {
                    CommandFreeze ( NULL, szArgument, true, true );
                }
                else if ( pPlayer->GetAdminLevel () >= GetLevel ( "freeze" ) )
                {
                    CommandFreeze ( pPlayer, szArgument, true, false );
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else if ( stricmp ( szCommand, "unfreeze" ) == 0 )
            {
                if ( bConsole )
                {
                    CommandFreeze ( NULL, szArgument, false, true );
                }
                else if ( pPlayer->GetAdminLevel () >= GetLevel ( "unfreeze" ) )
                {
                    CommandFreeze ( pPlayer, szArgument, false, false );
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else if ( stricmp ( szCommand, "startrace" ) == 0 )
            {
                if ( bConsole )
                {
                    CommandStartRace ( NULL, szFullText, true );
                }
                else if ( pPlayer->GetAdminLevel () >= GetLevel ( "startrace" ) )
                {
                    CommandStartRace ( pPlayer, szFullText, false );
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else if ( stricmp ( szCommand, "unban" ) == 0 )
            {
                if ( bConsole )
                {
                    if ( !CommandUnban ( NULL, szFullText, true ) )
                    {
                        CLogger::LogPrintf ( "IP specified is invalid. IP's must be of the format '0.0.0.0'\n" );
                    }
                }
                else if ( pPlayer->GetAdminLevel () >= GetLevel ( "unban" ) )
                {
                    if ( !CommandUnban ( pPlayer, szFullText, false ) )
                    {
                        SendText ( pPlayer, "IP specified is invalid. IP's must be of the format '0.0.0.0'" );
                    }
                }
                else
                {
                    CLogger::LogPrintf ( "ADMINRCON: '%s' attempted to use '%s' with insufficent clearance\n", szAdmin, szCommand );
                    SendText ( pPlayer, "Insufficent clearance to use this command. Type 'rcon help' for a list of available commands" );
                }
            }
            else
            {
                if ( !bConsole )
                {
                    CLogger::LogPrintf ( "ADMINRCON: Invalid Admin command '%s' used by '%s'\n", szCommand, szAdmin );
                    SendText ( pPlayer, "Invalid command. Type 'rcon help' for a list of available commands" );
                }
            }
        }
    }
}


CConsoleCommands::~CConsoleCommands ( void )
{
    list < SConsoleCommand* > ::iterator iter = m_Commands.begin ();
    for ( ; iter != m_Commands.end (); iter++ )
    {
        delete *iter;
    }
    m_Commands.clear ();
}


void CConsoleCommands::SetRemoteAdmin ( CRemoteAdmin* pRemoteAdmin )
{
    m_pRemoteAdmin = pRemoteAdmin;
}


void CConsoleCommands::Execute ( char* szText )
{
    Process ( NULL, szText, true );
}


CConsoleCommands::CConsoleCommands ( CGame* pGame, CPlayerManager* pPlayerManager, CRemoteAdmin* pRemoteAdmin, CRace* pRace, CMapList* pMapList )
{
    m_pGame = pGame;
    m_pPlayerManager = pPlayerManager;
    m_pRemoteAdmin = pRemoteAdmin;
    m_pRace = pRace;
    m_pMapList = pMapList;
}


void CConsoleCommands::Add ( const char* szName, const char* szHelp, int iLevel )
{
    SConsoleCommand* pCommand = new SConsoleCommand;
    strcpy ( pCommand->szName, szName );
    strcpy ( pCommand->szHelp, szHelp );
    pCommand->iLevel = iLevel;
    pCommand->bVisible = true;
    m_Commands.push_back ( pCommand );
}
