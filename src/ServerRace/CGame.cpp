/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CGame.cpp
*  PURPOSE:     The running server
*
*****************************************************************************/

#include "StdInc.h"
#include "CGame.h"
#include "CAntiCheat.h"
#include "CASE.h"
#include "CPacketTranslator.h"
#include "CRace.h"
#include "CRemoteAdmin.h"
#include "packets/CAdminChatPacket.h"
#include "packets/CConsoleTextPacket.h"
#include "packets/CKeysyncPacket.h"
#include "packets/CPacket5.h"
#include "packets/CPacket21.h"
#include "packets/CPacket22.h"
#include "packets/CPacket29.h"
#include "packets/CPacket31.h"
#include "packets/CPacket44.h"
#include "packets/CPacket48.h"
#include "packets/CPacket50.h"
#include "packets/CPacket51.h"
#include "packets/CPacket53.h"
#include "packets/CPacket60.h"
#include "packets/CPlayerChangeNickPacket.h"
#include "packets/CPlayerJoinCompletePacket.h"
#include "packets/CPlayerJoinDataPacket.h"
#include "packets/CPlayerListPacket.h"
#include "packets/CPlayerPingsPacket.h"
#include "packets/CPlayerTextPacket.h"
#include "packets/CTextListPacket.h"
#include "packets/CVehiclePuresyncPacket.h"
#include "packets/CVoteStartPacket.h"

CGame* g_pGame = NULL;

bool CGame::IsFinished ( void )
{
    return m_bFinished;
}


void CGame::HandleInput ( char* szText )
{
    if ( m_pConsoleCommands )
    {
        m_pConsoleCommands->Execute ( szText );
    }
}


void CGame::CancelMapCountdown ( void )
{
    if ( m_bMapForced )
    {
        m_ulNextMapTime = 0;
    }
}


BOOL WINAPI CGame::ConsoleControlHandler ( DWORD dwControlType )
{
    if ( dwControlType == CTRL_CLOSE_EVENT && g_pGame )
    {
        g_pGame->m_bFinished = true;
        return TRUE;
    }
    return FALSE;
}


void CGame::GetTag ( char* szBuffer, int iLength )
{
    if ( m_pPlayerManager && m_pMainConfig )
    {
        _snprintf ( szBuffer, iLength, "MTA Blue Racing mod %c:%c: %d/%d players %c:%c: %d maps %c:%c: %d/%d finished", 130, 130, m_pPlayerManager->Count (), m_pMainConfig->GetMaxPlayers (), 130, 130, m_pMapList->Count (), 130, 130, m_pRace->CountFinished ( false ), m_pPlayerManager->Count () );
    }
}


void CGame::StartMapCountdown ( unsigned long ulTime, bool bAnnounce, bool bVote, unsigned char ucType, unsigned char ucPlayerID )
{
    if ( bAnnounce )
    {
        m_pPlayerManager->BroadcastOnlyJoined ( CPacket44 ( ucType, ulTime / 1000, ucPlayerID ) );
    }
    m_ulNextMapTime = GetTime () + ulTime;
    m_bMapForced = false;
    m_bVote = bVote;
}


bool CGame::StartMap ( CMapListItem* pMap )
{
    m_pRace->Stop ( false );
    if ( m_pRace->Start ( pMap->GetName () ) )
    {
        CLogger::LogPrintf ( "MAPS: Started map '%s'\n", pMap->GetName () );
        if ( m_pRemoteAdmin )
        {
            m_pRemoteAdmin->NotifyMap ( pMap->m_uiIndex, 0, true, -1 );
        }
    }
    m_bMapForced = false;
    m_ulNextMapTime = 0;
    return true;
}


void CGame::Packet_Death ( CPacket29& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer )
    {
        Packet.SetPlayerID ( pPlayer->GetID () );
        m_pPlayerManager->BroadcastOnlyJoined ( Packet );
        pPlayer->SetDead ( true );
        pPlayer->m_ulRespawnSpeedTime = 0;
        CLogger::LogPrintf ( "DEATH: %s died\n", pPlayer->GetNick () );
        if ( m_pRemoteAdmin )
        {
            m_pRemoteAdmin->NotifyDeath ( pPlayer->GetID () );
        }

        if ( m_pRace->m_pMap )
        {
            if ( m_pRace->m_pMap->GetRespawnMode () == 0 )
            {
                unsigned int uiUnfinished = m_pRace->CountUnfinished ( true );
                if ( uiUnfinished == 1 )
                {
                    CPlayer* pLast = m_pRace->GetFirstAlive ();
                    if ( m_ulNextMapTime == 0 && pLast )
                    {
                        StartMapCountdown ( 5000, true, true, 5, pLast->GetID () );
                        return;
                    }
                }
                else if ( uiUnfinished != 0 )
                {
                    return;
                }
                StartMapCountdown ( 4000, true, true, 2, 0xFF );
            }
            else
            {
                unsigned long ulTime = m_pRace->GetTimeToRespawn ( pPlayer );
                if ( ulTime >= 3000 && ulTime <= 255000 )
                {
                    unsigned long ulEndTime = m_pRace->m_ulEndTime;
                    if ( ulEndTime == 0 || ulEndTime - GetTime () > ulTime + 1000 )
                    {
                        pPlayer->Send ( CPacket31 ( ulTime / 1000 ) );
                    }
                }
            }
        }
    }
}


void CGame::Packet_ChangeNick ( CPlayerChangeNickPacket& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer )
    {
        int iTime = time ( NULL );
        if ( iTime > pPlayer->GetNickChangeTime () + 60 )
        {
            const char* szNick = Packet.GetNick ();
            if ( szNick )
            {
                size_t sizeNick = strlen ( szNick );
                if ( sizeNick > 0 )
                {
                    if ( sizeNick <= 16 )
                    {
                        if ( !m_pPlayerManager->NickExists ( szNick ) )
                        {
                            CLogger::LogPrintf ( "NICK: %s is now known as %s\n", pPlayer->GetNick (), szNick );
                            pPlayer->SetNick ( szNick );
                            m_pPlayerManager->BroadcastOnlyJoined ( Packet );
                            if ( m_pRemoteAdmin )
                            {
                                m_pRemoteAdmin->NotifyNick ( pPlayer->GetID (), szNick );
                            }
                            pPlayer->SetNickChangeTime ( iTime );
                        }
                        else
                        {
                            pPlayer->Send ( CPacket60 ( "Nick is already in use" ) );
                        }
                    }
                    else
                    {
                        pPlayer->Send ( CPacket60 ( "Nick is too long" ) );
                    }
                }
                else
                {
                    pPlayer->Send ( CPacket60 ( "Nick is too short" ) );
                }
            }
        }
        else
        {
            pPlayer->Send ( CPacket60 ( "Nick change flood protection enabled. Please wait 60 seconds" ) );
        }
    }
}


void CGame::Packet_Quit ( CPacket5& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer )
    {
        if ( pPlayer->IsJoined () )
        {
            m_pRace->RemovePlayer ( pPlayer );
        }

        const char* szNick = pPlayer->GetNick ();
        if ( szNick )
        {
            CLogger::LogPrintf ( "QUIT: %s left the game\n", szNick );
        }

        if ( pPlayer->GetStatus () == CPlayer::STATUS_JOINED )
        {
            Packet.SetPlayerID ( pPlayer->GetID () );
            m_pPlayerManager->BroadcastOnlyJoined ( Packet, pPlayer );
            if ( m_pRemoteAdmin )
            {
                m_pRemoteAdmin->NotifyQuit ( pPlayer->GetID (), 0 );
            }
        }

        pPlayer->DestroyVehicle ();
        delete pPlayer;

        if ( m_pRace->IsStarted () )
        {
            unsigned int uiPlayers = m_pPlayerManager->CountJoined ();
            if ( uiPlayers == 0 )
            {
                m_pRace->Stop ( false );
                m_bMapForced = false;
                m_ulNextMapTime = 0;
            }
            else if ( uiPlayers > 1 )
            {
                if ( m_pRace->CountUnfinished ( true ) <= 1 )
                {
                    CPlayer* pLast = m_pRace->GetFirstAlive ();
                    if ( pLast )
                    {
                        StartMapCountdown ( 5000, true, true, 5, pLast->GetID () );
                    }
                    else
                    {
                        m_pRace->Stop ( true );
                        m_bMapForced = false;
                        m_ulNextMapTime = 0;
                    }
                }
            }
        }
    }
}


void CGame::Packet_Chat ( CConsoleTextPacket& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer && pPlayer->IsJoined () )
    {
        const char* szNick = pPlayer->GetNick ();
        if ( szNick )
        {
            const char* szText = Packet.GetText ();
            if ( szText )
            {
                Packet.SetPlayerID ( pPlayer->GetID () );
                m_pPlayerManager->BroadcastOnlyJoined ( Packet );
                CLogger::LogPrintf ( "CHAT: %s: %s\n", szNick, szText );
                if ( m_pRemoteAdmin )
                {
                    m_pRemoteAdmin->NotifyChat ( pPlayer->GetID (), szText, 2 );
                }
            }
        }
    }
}


void CGame::Packet_PrivateMessage ( CPlayerTextPacket& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer && pPlayer->IsJoined () )
    {
        CPlayer* pTarget = m_pPlayerManager->Get ( Packet.GetPlayerID () );
        if ( pTarget && pTarget->IsJoined () )
        {
            if ( pPlayer != pTarget )
            {
                const char* szNick = pPlayer->GetNick ();
                const char* szTarget = pTarget->GetNick ();
                const char* szText = Packet.GetText ();
                if ( szNick && szTarget && szText )
                {
                    pTarget->Send ( Packet );
                    CLogger::LogPrintf ( "PM: %s -> %s: %s\n", szNick, szTarget, szText );
                    if ( m_pRemoteAdmin )
                    {
                        m_pRemoteAdmin->NotifyPrivateMessage ( pPlayer->GetID (), pTarget->GetID (), szText );
                    }
                }
            }
            else
            {
                pPlayer->Send ( CPacket60 ( "You can't PM yourself" ) );
            }
        }
        else
        {
            pPlayer->Send ( CPacket60 ( "Player doesn't exist" ) );
        }
    }
}


void CGame::Packet_VehiclePuresync ( CVehiclePuresyncPacket& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer && pPlayer->IsJoined () )
    {
        pPlayer->SetSyncCount ( pPlayer->GetSyncCount () + 1 );
        unsigned long ulTime = GetTime ();
        if ( m_pMainConfig->m_bAntiCheatEnabled && ulTime >= pPlayer->GetSyncTime () )
        {
            if ( pPlayer->GetSyncCount () / 10 > 10 )
            {
                m_pConsoleCommands->Kick ( NULL, pPlayer, true, "Suspected cheating" );
                return;
            }
            pPlayer->SetSyncTime ( GetTime () + 10000 );
            pPlayer->SetSyncCount ( 0 );
        }
        m_pPlayerManager->BroadcastOnlyJoined ( Packet, pPlayer );
    }
}


void CGame::Packet_Keysync ( CKeysyncPacket& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer && pPlayer->IsJoined () )
    {
        pPlayer->SetLastKeys ( pPlayer->GetKeys () );
        CKeys Keys = Packet.GetKeys ();
        pPlayer->SetKeys ( Keys );
        Packet.SetPlayerID ( pPlayer->GetID () );
        m_pPlayerManager->BroadcastOnlyJoined ( Packet, pPlayer );
    }
}


void CGame::Packet_Vote ( CPacket51& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer && pPlayer->IsJoined () )
    {
        if ( m_pVoteManager->IsRunning () )
        {
            m_pVoteManager->Vote ( pPlayer, Packet.GetVote () == 0 );
        }
        else if ( m_pMapVote->IsRunning () )
        {
            m_pMapVote->Vote ( pPlayer, Packet.GetVote () );
        }
    }
}


void CGame::Packet_AdminCommand ( CAdminChatPacket& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer )
    {
        m_pConsoleCommands->Process ( pPlayer, Packet.GetText (), false );
    }
}


void CGame::Packet_AdminLogin ( CPacket53& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer )
    {
        m_pConsoleCommands->Login ( pPlayer, Packet.GetText () );
    }
}


void CGame::StartForcedMapCountdown ( const char* szMap, unsigned long ulTime, bool bAnnounce )
{
    if ( bAnnounce )
    {
        m_pPlayerManager->BroadcastOnlyJoined ( CPacket44 ( 3, ulTime / 1000, 0xFF ) );
    }
    m_ulNextMapTime = GetTime () + ulTime;
    m_bMapForced = true;
    if ( szMap )
    {
        strncpy ( m_szForcedMap, szMap, 64 );
        m_szForcedMap [64] = 0;
    }
    else
    {
        m_szForcedMap [0] = 0;
    }
}


bool CGame::StartMap ( const char* szMap )
{
    CMapListItem* pMap = m_pMapList->Get ( szMap );
    if ( pMap )
    {
        return StartMap ( pMap );
    }
    return false;
}


void CGame::PulseMapCountdown ( void )
{
    if ( m_ulNextMapTime != 0 && GetTime () >= m_ulNextMapTime )
    {
        if ( m_bMapForced )
        {
            if ( m_szForcedMap [0] != 0 )
            {
                StartMap ( m_szForcedMap );
            }
            else
            {
                CMapListItem* pMap = m_pMapList->GetRandom ();
                if ( pMap )
                {
                    StartMap ( pMap );
                }
            }
        }
        else
        {
            m_pRace->Stop ( true );
        }
        m_ulNextMapTime = 0;
    }
}


void CGame::StartNomination ( bool bIncludeLastMap )
{
    if ( !m_pMapVote->IsRunning () )
    {
        unsigned int uiMaps = m_pMainConfig->m_uiMaxNominationMaps;
        m_pMapVote->ClearMaps ();
        CVoteStartPacket VotePacket ( 0xFF, 10, true, "Map Nomination 1" );

        if ( m_pMapList->Count () > uiMaps )
        {
            for ( unsigned int i = 0; i < uiMaps; i++ )
            {
                if ( m_pMapRandomizer->Count () == 0 )
                {
                    m_pMapRandomizer->Fill ( m_pMapList );
                }
                char szMap [65];
                if ( m_pMapRandomizer->GetNext ( szMap ) )
                {
                    m_pMapVote->AddMap ( szMap );
                    VotePacket.Add ( szMap );
                }
            }
        }
        else
        {
            list < CMapListItem* > ::iterator iter = m_pMapList->IterBegin ();
            for ( ; iter != m_pMapList->IterEnd (); iter++ )
            {
                CMapListItem* pMap = *iter;
                m_pMapVote->AddMap ( pMap->GetName () );
                VotePacket.Add ( pMap->GetName () );
            }
        }

        if ( VotePacket.Count () > 0 )
        {
            if ( bIncludeLastMap && m_pMainConfig->m_bIncludeLastMapInNomination )
            {
                const char* szLastMap = m_pRace->m_szLastMap;
                if ( szLastMap [0] != 0 && m_pMapVote->FindMap ( szLastMap ) == 0xFF )
                {
                    VotePacket.Add ( szLastMap );
                    m_pMapVote->AddMap ( szLastMap );
                }
            }

            m_pMapVote->SetDuration ( 10000 );
            m_pMapVote->Start ();
            m_pPlayerManager->BroadcastOnlyJoined ( VotePacket );
            CLogger::LogPrint ( "VOTE: Map nomination started\n" );
            m_bNomination = true;
        }
    }
}


void CGame::FinishNomination ( void )
{
    unsigned int uiFirst = m_pMapVote->GetRanking ( 0 );
    unsigned int uiSecond = m_pMapVote->GetRanking ( 1 );
    unsigned int uiThird = m_pMapVote->GetRanking ( 2 );
    const char* szFirst = m_pMapVote->GetMap ( uiFirst );
    const char* szSecond = m_pMapVote->GetMap ( uiSecond );
    if ( !szFirst )
    {
        m_pPlayerManager->BroadcastOnlyJoined ( CPacket50 () );
    }
    else
    {
        char szFirstMap [65];
        strncpy ( szFirstMap, szFirst, 64 );
        szFirstMap [64] = 0;

        if ( m_pMapVote->CountVotedMaps () > 2 && uiSecond != 0xFF && uiThird != 0xFF )
        {
            if ( !szSecond )
            {
                m_pPlayerManager->BroadcastOnlyJoined ( CPacket50 () );
            }
            else
            {
                char szSecondMap [65];
                strncpy ( szSecondMap, szSecond, 64 );
                szSecondMap [64] = 0;
                m_pMapVote->ClearMaps ();
                m_pMapVote->AddMap ( szFirstMap );
                m_pMapVote->AddMap ( szSecondMap );
                m_pMapVote->SetDuration ( 10000 );
                m_pMapVote->Start ();
                CVoteStartPacket VotePacket ( 0xFF, 10, true, "Map Nomination 2" );
                VotePacket.Add ( szFirstMap );
                VotePacket.Add ( szSecondMap );
                m_pPlayerManager->BroadcastOnlyJoined ( VotePacket );
                CLogger::LogPrint ( "VOTE: Second map nomination started\n" );
                m_bNomination = false;
                return;
            }
        }
        else
        {
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket50 () );
            CMapListItem* pMap = m_pMapList->Get ( szFirst );
            if ( pMap )
            {
                StartMap ( pMap );
            }
        }
    }
    m_pMapVote->Stop ();
    m_bNomination = false;
}


void CGame::Packet_JoinData ( CPlayerJoinDataPacket& Packet )
{
    if ( Packet.GetNick () )
    {
        char szBuffer [32];
        strncpy ( szBuffer, Packet.GetNick (), 32 );
        char* szNick = RemoveFormatCharacters ( szBuffer );

        bool bPasswordOK = true;
        if ( m_pMainConfig->HasPassword () )
        {
            const char* szHash = Packet.GetPassword ();
            const char* szPassword = m_pMainConfig->m_szPassword;
            CMD5Hasher Hasher;
            MD5 Hash;
            if ( szPassword && Hasher.Calculate ( szPassword, strlen ( szPassword ), Hash ) && memcmp ( &Hash, szHash, 16 ) != 0 )
            {
                bPasswordOK = false;
            }
        }

        size_t sizeNick = strlen ( szNick );
        if ( sizeNick > 0 && sizeNick <= 16 )
        {
            CPlayer* pPlayer = m_pPlayerManager->Create ( Packet.GetSource () );
            if ( pPlayer )
            {
                if ( !m_pPlayerManager->NickExists ( szNick ) )
                {
                    if ( bPasswordOK )
                    {
                        if ( !m_ConnectHistory.IsFlooding ( Packet.GetSourceIP () ) )
                        {
                            pPlayer->SetNick ( szNick );
                            pPlayer->SetVersion ( Packet.GetVersion () );
                            pPlayer->SetBitStreamVersion ( Packet.GetBitStreamVersion () );
                            pPlayer->Send ( CPlayerJoinCompletePacket ( 0, 2, 0 ) );

                            char szIP [22];
                            CLogger::LogPrintf ( "CONNECT: %s connected (IP: %s)\n", szNick, pPlayer->GetSourceIP ( szIP ) );

                            CTextListPacket MapListPacket;
                            list < CMapListItem* > ::iterator iter = m_pMapList->IterBegin ();
                            for ( ; iter != m_pMapList->IterEnd (); iter++ )
                            {
                                MapListPacket.Add ( (*iter)->GetName () );
                            }
                            pPlayer->Send ( MapListPacket );
                        }
                        else
                        {
                            pPlayer->Send ( CPlayerJoinCompletePacket ( 2, 2, 0 ) );
                            char szIP [22];
                            CLogger::LogPrintf ( "CONNECT: %s failed to connect (IP: %s - Join flood)\n", szNick, pPlayer->GetSourceIP ( szIP ) );
                            m_pPlayerManager->Delete ( pPlayer );
                        }
                    }
                    else
                    {
                        pPlayer->Send ( CPlayerJoinCompletePacket ( 1, 2, 0 ) );
                        char szIP [22];
                        CLogger::LogPrintf ( "CONNECT: %s failed to connect (IP: %s - Wrong password)\n", szNick, pPlayer->GetSourceIP ( szIP ) );
                        m_pPlayerManager->Delete ( pPlayer );
                    }
                }
                else
                {
                    pPlayer->Send ( CPlayerJoinCompletePacket ( 3, 2, 0 ) );
                    char szIP [22];
                    CLogger::LogPrintf ( "CONNECT: %s failed to connect (nickname already in use)\n", pPlayer->GetSourceIP ( szIP ) );
                    m_pPlayerManager->Delete ( pPlayer );
                }
            }
        }
    }
}


void CGame::Packet_VoteCommand ( CPacket48& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer && pPlayer->IsJoined () )
    {
        const char* szNick = pPlayer->GetNick ();
        if ( szNick )
        {
            if ( Packet.GetText () )
            {
                char szText [129];
                strcpy ( szText, Packet.GetText () );
                char* szCommand = strtok ( szText, " " );
                char* szArgument = strtok ( NULL, "" );
                if ( szCommand )
                {
                    if ( !m_pVoteManager->IsRunning () && !m_pMapVote->IsRunning () && !m_pVoteManager->IsFinished () )
                    {
                        if ( stricmp ( szCommand, "map" ) == 0 || stricmp ( szCommand, "race" ) == 0 )
                        {
                            if ( szArgument )
                            {
                                if ( m_pMainConfig->m_bInstantVoteMapEnabled )
                                {
                                    unsigned long ulTime = GetTime ();
                                    unsigned int uiPlayers = m_pPlayerManager->CountJoined ();
                                    if ( uiPlayers <= 2 || ulTime >= pPlayer->GetVoteTime () + m_pMainConfig->GetInstantVoteMapTimeDelay () )
                                    {
                                        if ( uiPlayers <= 2 || ulTime >= m_ulLastVoteTime + m_pMainConfig->GetInstantVoteMapGlobalTimeDelay () )
                                        {
                                            m_pVoteManager->SetRequired ( m_pMainConfig->GetInstantVoteMapPercentage () );
                                            if ( strcmp ( szArgument, "*" ) == 0 )
                                            {
                                                if ( m_pMapList->Count () > 0 )
                                                {
                                                    CVoteStartPacket VotePacket ( pPlayer->GetID (), m_pVoteManager->GetDuration () / 1000, true, "Change to a random map?" );
                                                    VotePacket.Add ( "Yes" );
                                                    VotePacket.Add ( "No" );
                                                    m_pPlayerManager->BroadcastOnlyJoined ( VotePacket, pPlayer );
                                                    VotePacket.SetC ( false );
                                                    pPlayer->Send ( VotePacket );

                                                    m_szVoteMap = new char [2];
                                                    strcpy ( m_szVoteMap, "*" );
                                                    CLogger::LogPrintf ( "VOTE: %s initiated a vote for a random map\n", szNick );
                                                    m_pVoteManager->Start ( pPlayer );
                                                    pPlayer->SetVoteTime ( ulTime );
                                                }
                                                else
                                                {
                                                    pPlayer->Send ( CPacket60 ( "There are no maps in this server" ) );
                                                }
                                            }
                                            else
                                            {
                                                CMapListItem* pMap = m_pMapList->Get ( szArgument );
                                                if ( pMap )
                                                {
                                                    char szTitle [256];
                                                    _snprintf ( szTitle, 256, "Change map to %s?", pMap->GetName () );
                                                    CVoteStartPacket VotePacket ( pPlayer->GetID (), m_pVoteManager->GetDuration () / 1000, true, szTitle );
                                                    VotePacket.Add ( "Yes" );
                                                    VotePacket.Add ( "No" );
                                                    m_pPlayerManager->BroadcastOnlyJoined ( VotePacket, pPlayer );
                                                    VotePacket.SetC ( false );
                                                    pPlayer->Send ( VotePacket );

                                                    m_szVoteMap = new char [ strlen ( pMap->GetName () ) + 1 ];
                                                    strcpy ( m_szVoteMap, pMap->GetName () );
                                                    CLogger::LogPrintf ( "VOTE: %s initiated a vote for '%s'\n", szNick, pMap->GetName () );
                                                    m_pVoteManager->Start ( pPlayer );
                                                    m_ulLastVoteTime = ulTime;
                                                    pPlayer->SetVoteTime ( ulTime );
                                                }
                                                else
                                                {
                                                    pPlayer->Send ( CPacket60 ( "No such race" ) );
                                                }
                                            }
                                        }
                                        else
                                        {
                                            pPlayer->Send ( CPacket60 ( "Server has a timelimit between instant votes. Please wait." ) );
                                        }
                                    }
                                    else
                                    {
                                        pPlayer->Send ( CPacket60 ( "You can't initiate instant votes this often. Please wait." ) );
                                    }
                                }
                                else
                                {
                                    pPlayer->Send ( CPacket60 ( "Instant voting for maps is disabled in this server" ) );
                                }
                            }
                            else
                            {
                                pPlayer->Send ( CPacket60 ( "No mapname specified" ) );
                            }
                        }
                        else
                        {
                            char szBuffer [64];
                            _snprintf ( szBuffer, 64, "Unrecognized vote argument (%s)", szCommand );
                            pPlayer->Send ( CPacket60 ( szBuffer ) );
                        }
                    }
                    else
                    {
                        pPlayer->Send ( CPacket60 ( "A vote is already in progress" ) );
                    }
                }
                else
                {
                    pPlayer->Send ( CPacket60 ( "Syntax error" ) );
                }
            }
            else
            {
                pPlayer->Send ( CPacket60 ( "Syntax error" ) );
            }
        }
    }
}


CGame::~CGame ( void )
{
    SetConsoleCtrlHandler ( ConsoleControlHandler, FALSE );
    CLogger::LogPrint ( "CLOSE: Server stopped!\n\n" );

    g_pNetServer->StopNetwork ();
    g_pNetServer->RegisterPacketHandler ( NULL, true );

    delete m_pAntiCheat;
    delete m_pVoteManager;
    delete m_pMapVote;
    delete m_pRace;
    delete m_pMapRandomizer;
    delete m_pMapList;
    delete m_pPacketTranslator;
    delete m_pPlayerManager;
    delete m_pVehicleManager;
    delete m_pMainConfig;
    delete m_pConsoleCommands;
    delete m_pRemoteAdmin;
    delete m_pASE;

    if ( m_szServerPassword )
    {
        delete [] m_szServerPassword;
    }

    g_pGame = NULL;
}


void CGame::PulseVotes ( void )
{
    if ( m_pVoteManager->IsFinished () )
    {
        unsigned char ucYes = m_pVoteManager->GetYesCount ();
        unsigned char ucNo = m_pVoteManager->GetNoCount ();
        if ( m_szVoteMap && m_pVoteManager->GetStatus () == CVoteManager::VOTE_PASSED )
        {
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket51 ( 1, ucYes, ucNo ) );
            CLogger::LogPrintf ( "VOTE: Vote passed [%u/%u]\n", ucYes, ucNo );
            const char* szMap = NULL;
            if ( strcmp ( m_szVoteMap, "*" ) == 0 )
            {
                CMapListItem* pMap = m_pMapList->GetRandom ();
                if ( pMap )
                {
                    if ( m_pRace->CanStart ( pMap->GetName () ) )
                    {
                        szMap = pMap->GetName ();
                    }
                }
                else
                {
                    CLogger::ErrorPrintf ( "Couldn't start a random map because there are no maps on the server\n" );
                    m_pPlayerManager->BroadcastOnlyJoined ( CPacket60 ( "Couldn't start a random map because there are no maps on the server" ) );
                }
            }
            else
            {
                if ( m_pRace->CanStart ( m_szVoteMap ) )
                {
                    szMap = m_szVoteMap;
                }
            }

            if ( szMap )
            {
                m_bMapForced = false;
                m_ulNextMapTime = 0;
                m_pRace->Stop ( false );
                if ( m_pRace->Start ( szMap ) )
                {
                    CLogger::LogPrintf ( "MAPS: Started map '%s'\n", szMap );
                    if ( m_pRemoteAdmin )
                    {
                        CMapListItem* pMap = m_pMapList->Get ( szMap );
                        if ( pMap )
                        {
                            m_pRemoteAdmin->NotifyMap ( pMap->m_uiIndex, 0, true, -1 );
                        }
                    }
                }
                if ( m_szVoteMap )
                {
                    delete [] m_szVoteMap;
                    m_szVoteMap = NULL;
                }
            }
        }
        else
        {
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket51 ( 0, ucYes, ucNo ) );
            CLogger::LogPrintf ( "VOTE: Voting cancelled [%u/%u]\n", ucYes, ucNo );
        }
        m_pVoteManager->Reset ();
    }
    else if ( m_pMapVote->IsRunning () && m_pMapVote->IsFinished () )
    {
        if ( m_bNomination )
        {
            m_bNomination = false;
            FinishNomination ();
        }
        else
        {
            const char* szMap = m_pMapVote->GetMap ( m_pMapVote->GetRanking ( 0 ) );
            if ( szMap )
            {
                m_pPlayerManager->BroadcastOnlyJoined ( CPacket50 () );
                StartMap ( szMap );
                m_pMapVote->Stop ();
            }
            else
            {
                m_pPlayerManager->BroadcastOnlyJoined ( CPacket60 ( "Error during nomination. Renominating..." ) );
                CLogger::ErrorPrintf ( "%s", "Error during nomination. Renominating...\n" );
                StartNomination ( true );
            }
        }
    }
}


void CGame::Join ( CPlayer* pPlayer )
{
    pPlayer->SetDead ( true );
    pPlayer->SetStatus ( CPlayer::STATUS_JOINED );
    CLogger::LogPrintf ( "JOIN: %s joined the game\n", pPlayer->GetNick () );
    pPlayer->Send ( CPacket21 ( pPlayer->GetID (), m_pPlayerManager->CountJoined () ) );

    CPlayerListPacket JoinPacket;
    JoinPacket.Add ( pPlayer );
    m_pPlayerManager->BroadcastOnlyJoined ( JoinPacket, pPlayer );

    if ( m_pRemoteAdmin )
    {
        m_pRemoteAdmin->NotifyJoin ( pPlayer->GetID () );
    }

    CPlayerListPacket ListPacket;
    list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        if ( pPlayer != *iter && (*iter)->IsJoined () )
        {
            ListPacket.Add ( *iter );
        }
    }
    pPlayer->Send ( ListPacket );

    m_pRace->Join ( pPlayer );

    if ( m_pMapList->Count () == 0 )
    {
        pPlayer->Send ( CPacket60 ( "This server doesn't have any maps" ) );
    }
}


void CGame::Packet_Join ( CPacket22& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer )
    {
        if ( pPlayer->IsConnecting () )
        {
            m_pConsoleCommands->Kick ( NULL, pPlayer, true, "Protocol error" );
        }
        else
        {
            pPlayer->SetStatus ( 1 );
            if ( !m_pMainConfig->m_bAntiCheatEnabled )
            {
                Join ( pPlayer );
            }
        }
    }
}


CGame::CGame ( void )
{
    g_pGame = this;
    srand ( time ( NULL ) );
    InitializeTime ();

    m_pRemoteAdmin = NULL;
    m_pASE = NULL;
    m_pMainConfig = new CMainConfig ( "mtaserver.conf" );
    m_pPlayerManager = new CPlayerManager;
    m_pVehicleManager = new CVehicleManager;
    m_pPacketTranslator = new CPacketTranslator ( m_pPlayerManager );
    m_pMapList = new CMapList;
    m_pMapRandomizer = new CMapRandomizer;
    m_pRace = new CRace ( this, m_pPlayerManager, m_pVehicleManager, m_pMapList, m_pMainConfig );
    m_pMapVote = new CMapVote;
    m_pVoteManager = new CVoteManager;
    m_pConsoleCommands = new CConsoleCommands ( this, m_pPlayerManager, m_pRemoteAdmin, m_pRace, m_pMapList );
    m_pAntiCheat = new CAntiCheat ( this, m_pPlayerManager, m_pRace, m_pConsoleCommands );
    m_iNextPings = 0;
    m_ucLastPingPlayer = 0;
    m_szVoteMap = NULL;
    m_szServerPassword = NULL;
    m_bNomination = false;
    m_bMapForced = false;
    m_bVote = false;
    memset ( m_szForcedMap, 0, 65 );
    m_ulNextMapTime = 0;
    m_iMapListTime = 0;
    m_bFinished = false;
    m_ulLastVoteTime = 0;

    SetConsoleCtrlHandler ( ConsoleControlHandler, TRUE );
}


bool CGame::ProcessPacket ( CPacket& Packet )
{
    switch ( Packet.GetPacketID () )
    {
        case 3:
        case 59:
            return true;

        case 4:
            Packet_JoinData ( static_cast < CPlayerJoinDataPacket& > ( Packet ) );
            return true;

        case 22:
            Packet_Join ( static_cast < CPacket22& > ( Packet ) );
            return true;

        case 29:
            Packet_Death ( static_cast < CPacket29& > ( Packet ) );
            return true;

        case 30:
            Packet_ChangeNick ( static_cast < CPlayerChangeNickPacket& > ( Packet ) );
            return true;

        case 5:
            Packet_Quit ( static_cast < CPacket5& > ( Packet ) );
            return true;

        case 24:
            Packet_Chat ( static_cast < CConsoleTextPacket& > ( Packet ) );
            return true;

        case 62:
            Packet_PrivateMessage ( static_cast < CPlayerTextPacket& > ( Packet ) );
            return true;

        case 26:
            Packet_VehiclePuresync ( static_cast < CVehiclePuresyncPacket& > ( Packet ) );
            return true;

        case 25:
            Packet_Keysync ( static_cast < CKeysyncPacket& > ( Packet ) );
            return true;

        case 48:
            Packet_VoteCommand ( static_cast < CPacket48& > ( Packet ) );
            return true;

        case 51:
            Packet_Vote ( static_cast < CPacket51& > ( Packet ) );
            return true;

        case 52:
            Packet_AdminCommand ( static_cast < CAdminChatPacket& > ( Packet ) );
            return true;

        case 53:
            Packet_AdminLogin ( static_cast < CPacket53& > ( Packet ) );
            return true;

        default:
            break;
    }

    if ( m_pRace->ProcessPacket ( Packet ) )
    {
        return true;
    }
    if ( m_pAntiCheat->ProcessPacket ( Packet ) )
    {
        return true;
    }
    return false;
}


void CGame::PulsePings ( void )
{
    if ( m_pPlayerManager->Count () > 0 )
    {
        if ( time ( NULL ) >= m_iNextPings )
        {
            CPlayer* pPlayer = m_pPlayerManager->GetNext ( m_ucLastPingPlayer );
            if ( pPlayer )
            {
                m_ucLastPingPlayer = pPlayer->GetID ();
                if ( pPlayer->IsJoined () )
                {
                    CPlayerPingsPacket PingsPacket;
                    list < CPlayer* > ::iterator iter;
                    for ( iter = m_pPlayerManager->IterBegin (); iter != m_pPlayerManager->IterEnd (); iter++ )
                    {
                        PingsPacket.Add ( *iter );
                    }
                    pPlayer->Send ( PingsPacket );
                }
            }
            m_iNextPings = time ( NULL ) + 4000 / m_pPlayerManager->Count () / 1000;
        }
    }
}


void CGame::DoPulse ( void )
{
    list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        if ( (*iter)->GetStatus () == 0 )
        {
            if ( GetTime () > (*iter)->GetConnectTime () + 90000 )
            {
                char szIP [64];
                CLogger::LogPrintf ( "INFO: %s (%s) timed out during connect\n", (*iter)->GetNick (), (*iter)->GetSourceIP ( szIP ) );
                delete *iter;
                break;
            }
        }
    }

    g_pNetServer->DoPulse ();

    unsigned int uiPlayers = m_pPlayerManager->CountJoined ();
    m_pVoteManager->Evaluate ( uiPlayers );
    m_pMapVote->DoPulse ( uiPlayers );
    m_pRace->DoPulse ();
    m_pAntiCheat->DoPulse ();
    PulsePings ();
    PulseVotes ();

    if ( m_iMapListTime == 0 || time ( NULL ) > m_iMapListTime + 60 )
    {
        if ( m_pMapList->Refresh () )
        {
            CTextListPacket MapListPacket;
            list < CMapListItem* > ::iterator iterMap = m_pMapList->IterBegin ();
            for ( ; iterMap != m_pMapList->IterEnd (); iterMap++ )
            {
                MapListPacket.Add ( (*iterMap)->GetName () );
            }
            m_pPlayerManager->Broadcast ( MapListPacket );
            if ( m_pRemoteAdmin )
            {
                m_pRemoteAdmin->SendMapList ( true, 0 );
            }
            CLogger::LogPrintf ( "MAPS: Maps reloaded (changes detected)\n" );
        }
        m_iMapListTime = time ( NULL );
    }

    PulseMapCountdown ();

    if ( !m_pRace->IsStarted () && m_ulNextMapTime == 0 && !m_pVoteManager->IsRunning () && !m_pVoteManager->IsFinished () && !m_pMapVote->IsRunning () && m_pPlayerManager->CountJoined () >= 1 )
    {
        if ( m_pMainConfig->m_bMapNominationEnabled )
        {
            StartNomination ( true );
        }
        else
        {
            StartForcedMapCountdown ( NULL, 5000, true );
        }
    }

    if ( m_pRemoteAdmin )
    {
        m_pRemoteAdmin->PulseShutdown ();
        m_pRemoteAdmin->PulsePings ();

        sockaddr_in Address;
        char szBuffer [1024] = "";
        while ( m_pRemoteAdmin->IsDataAvailable ( 0 ) )
        {
            int iLength = m_pRemoteAdmin->Receive ( &Address, szBuffer, 1024 );
            if ( iLength <= 0 )
            {
                break;
            }
            if ( iLength < 256 && szBuffer [0] == 'm' )
            {
                m_pRemoteAdmin->ProcessMessage ( &Address, &szBuffer [1] );
            }
        }
    }

    if ( m_pASE )
    {
        m_pASE->DoPulse ();
    }
}


bool CGame::StaticProcessPacket ( unsigned char ucPacketID, NetServerPlayerID& Socket, NetServerBitStreamInterface& BitStream )
{
    CPacket* pPacket = g_pGame->m_pPacketTranslator->Translate ( Socket, ucPacketID, BitStream );
    if ( pPacket )
    {
        bool bReturn = g_pGame->ProcessPacket ( *pPacket );
        delete pPacket;
        return bReturn;
    }
    return false;
}


bool CGame::Start ( void )
{
    if ( !m_pMainConfig->Load () )
    {
        return false;
    }
    if ( !m_pMainConfig->LoadCommands ( m_pConsoleCommands ) )
    {
        return false;
    }

    if ( m_pMainConfig->HasLogFile () && m_pMainConfig->GetLogFile () )
    {
        CLogger::SetLogFile ( m_pMainConfig->GetLogFile () );
    }

    if ( !m_pMapList->Refresh () )
    {
        CLogger::ErrorPrintf ( "No .map files found. Please check your \\maps directory for map files\n\n" );
    }

    g_pNetServer->RegisterPacketHandler ( StaticProcessPacket, true );
    if ( !g_pNetServer->StartNetwork ( m_pMainConfig->GetServerPort (), m_pMainConfig->GetMaxPlayers () ) )
    {
        return false;
    }

    CLogger::LogPrintfNoStamp ( "######\nName: '%s'\nPort: %u\nMod: San Andreas : Race Mod 1.1.1\nMax Players: %u\n\n", m_pMainConfig->GetServerName (), m_pMainConfig->GetServerPort (), m_pMainConfig->GetMaxPlayers () );
    CLogger::LogPrintfNoStamp ( "######\nServer successfully started on port %d\nType 'quit' to shut the server down\n\n", m_pMainConfig->GetServerPort () );

    if ( m_pMainConfig->HasLogFile () && m_pMainConfig->GetLogFile () )
    {
        CLogger::LogPrintf ( "Server log being saved to '%s'\n", m_pMainConfig->GetLogFile () );
    }

    if ( m_pMainConfig->HasPassword () )
    {
        if ( strlen ( m_pMainConfig->m_szPassword ) > 32 )
        {
            CLogger::ErrorPrintf ( "Server password is too long! Max 32 characters!\n" );
            return false;
        }
        m_szServerPassword = new char [ strlen ( m_pMainConfig->m_szPassword ) + 1 ];
        strcpy ( m_szServerPassword, m_pMainConfig->m_szPassword );
        CLogger::LogPrintf ( "Server password set to '%s'\n", m_szServerPassword );
        if ( m_pMainConfig->m_bAdminServer )
        {
            CLogger::LogPrint ( "Password can be changed from Remote Admin\n" );
        }
    }

    if ( m_pMainConfig->m_bAdminServer )
    {
        int iPort = m_pMainConfig->m_usAdminPort;
        m_pRemoteAdmin = new CRemoteAdmin ( iPort, this, m_pPlayerManager, m_pMapList, m_pRace, m_pMainConfig->IsAdminShutdownAllowed (), &m_bFinished, m_pMainConfig->HasPassword (), m_szServerPassword, m_pMainConfig->m_szAdminPassword, m_pMainConfig->GetMaxPlayers () );
        m_pConsoleCommands->SetRemoteAdmin ( m_pRemoteAdmin );
        m_pRace->SetRemoteAdmin ( m_pRemoteAdmin );
    }

    if ( !m_pVehicleManager->GetColorManager ()->Load ( "vehiclecolors.conf" ) )
    {
        if ( m_pVehicleManager->GetColorManager ()->Generate ( "vehiclecolors.conf" ) )
        {
            if ( !m_pVehicleManager->GetColorManager ()->Load ( "vehiclecolors.conf" ) )
            {
                CLogger::ErrorPrintf ( "%s", "Loading 'vehiclecolors.conf' failed\n " );
            }
        }
        else
        {
            CLogger::ErrorPrintf ( "%s", "Generating a new 'vehiclecolors.conf' failed\n " );
        }
    }

    if ( m_pMainConfig->m_bASE )
    {
        m_pASE = new CASE ( m_pMainConfig, m_pPlayerManager, m_pRemoteAdmin, m_pMainConfig->GetServerPort (), NULL );

        char szURL [256] = "";
        CLogger::LogPrint ( "Querying game-monitor.com master server...\n" );
        CHTTPClient Client;
        sprintf ( szURL, "http://master.game-monitor.com/heartbeat.php?p=%u&e=3", m_pMainConfig->GetServerPort () + 123 );
        if ( !Client.Get ( szURL ) )
        {
            CLogger::LogPrintf ( "Querying game-monitor.com failed! (%s)\n", Client.GetLastError () );
        }
    }

    bool bAntiCheat = m_pMainConfig->m_bAntiCheatEnabled;
    m_pAntiCheat->SetEnabled ( bAntiCheat );
    if ( bAntiCheat )
    {
        if ( m_pMainConfig->m_bAutoUpdateAntiCheat )
        {
            CHTTPClient Client;
            CLogger::LogPrint ( "Connecting to update server...\n" );
            if ( Client.Get ( "http://www.mtavc.com/sar1_001.def", "anticheat_11.def" ) )
            {
                CLogger::LogPrint ( "Anticheat definition file updated!\n" );
            }
            else
            {
                CLogger::LogPrintf ( "WARNING: Updating anticheat definitions failed (%s)\n                    Your definitions might be out of date.\n", Client.GetLastError () );
            }
        }
        if ( !m_pAntiCheat->Load ( "anticheat_11.def" ) )
        {
            CLogger::LogPrint ( "WARNING: Loading 'anticheat.def' failed! Anti-cheat is disabled.\n" );
        }
    }
    else
    {
        CLogger::LogPrint ( "Anti-cheat is disabled.\n" );
    }
    return true;
}
