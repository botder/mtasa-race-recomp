/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CRemoteAdmin.cpp
*  PURPOSE:     Remote administration over UDP
*
*****************************************************************************/

#include "StdInc.h"
#include "CGame.h"
#include "CRace.h"
#include "CRemoteAdmin.h"
#include "CRemoteAdminSessions.h"
#include "packets/CAdminChatPacket.h"
#include "packets/CPacket54.h"
#include "packets/CPacket55.h"
#include "packets/CPacket56.h"
#include "packets/CPacket60.h"
#include "packets/CPacket64.h"
#include "packets/CPacket66.h"

void CRemoteAdmin::PulseShutdown ( void )
{
    if ( m_bShutdownPending && m_pSessions )
    {
        int i = 0;
        int iCount = 0;
        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                if ( m_pSessions->IsShutdownRequested ( i ) )
                {
                    if ( time ( NULL ) > m_pSessions->GetShutdownTime ( i ) + 5 )
                    {
                        m_bShutdownPending = false;
                        m_pSessions->SetShutdownRequested ( i, false );
                        return;
                    }
                }
                iCount++;
            }
        }
    }
}

bool CRemoteAdmin::IsDataAvailable ( long lTimeout )
{
    bool bAvailable = false;
    if ( m_bListening )
    {
        timeval Timeout;
        Timeout.tv_sec = 0;
        Timeout.tv_usec = lTimeout;

        fd_set Sockets;
        FD_ZERO ( &Sockets );
        FD_SET ( m_Socket, &Sockets );

        if ( select ( m_Socket + 1, &Sockets, NULL, NULL, &Timeout ) != SOCKET_ERROR )
        {
            if ( FD_ISSET ( m_Socket, &Sockets ) )
            {
                bAvailable = true;
            }
        }
    }
    return bAvailable;
}

int CRemoteAdmin::Receive ( sockaddr_in* pAddress, char* szBuffer, int iLength )
{
    int iReceived = 0;
    if ( m_bListening )
    {
        int iAddressLength = sizeof ( sockaddr_in );
        iReceived = recvfrom ( m_Socket, szBuffer, iLength, 0, reinterpret_cast < sockaddr* > ( pAddress ), &iAddressLength );
        m_iBytesReceived += iReceived;
    }
    return iReceived;
}

void CRemoteAdmin::Send ( sockaddr_in* pAddress, const char* szBuffer, int iLength )
{
    int iSent = sendto ( m_Socket, szBuffer, iLength, 0, reinterpret_cast < sockaddr* > ( pAddress ), sizeof ( sockaddr_in ) );
    m_iBytesSent += iSent;
}

bool CRemoteAdmin::Listen ( int iPort, const char* szIP )
{
    if ( iPort > 0 )
    {
        m_iBytesReceived = 0;
        m_iBytesSent = 0;

        if ( !InitializeSockets () )
        {
            CLogger::LogPrintf ( "ERROR: Unable to complete WSAStartup for admininstration\n" );
        }

        m_Socket = socket ( AF_INET, SOCK_DGRAM, 0 );
        if ( m_Socket == INVALID_SOCKET )
        {
            CleanupSockets ();
            CLogger::LogPrintf ( "ERROR: Unable to get an open socket for admininstration\n" );
            return false;
        }

        m_Address.sin_family = AF_INET;
        if ( !szIP )
        {
            m_Address.sin_addr.s_addr = INADDR_ANY;
        }
        else
        {
            m_Address.sin_addr.s_addr = inet_addr ( szIP );
        }
        m_iPort = iPort;
        m_Address.sin_port = htons ( static_cast < unsigned short > ( m_iPort ) );
        memset ( m_Address.sin_zero, 0, 8 );

        if ( bind ( m_Socket, reinterpret_cast < sockaddr* > ( &m_Address ), sizeof ( sockaddr_in ) ) == SOCKET_ERROR )
        {
            CleanupSockets ();
            CLogger::LogPrintf ( "ERROR: Unable to start Administration Listener, port %d is in use\n", iPort );
            return false;
        }

        m_bListening = true;
    }
    return true;
}

void CRemoteAdmin::NotifyJoin ( unsigned char ucPlayerID )
{
    if ( m_pSessions )
    {
        CPlayer* pPlayer = m_pPlayerManager->Get ( ucPlayerID );
        if ( pPlayer )
        {
            int i = 0;
            int iCount = 0;
            char szBuffer [256] = "";
            const char* szNick = pPlayer->GetNick ();

            char szIP [256] = "";
            unsigned short usPort = 0;
            g_pNetServer->GetPlayerIP ( const_cast < NetServerPlayerID& > ( pPlayer->GetSocket () ), szIP, &usPort );

            szBuffer [0] = 'm';
            szBuffer [1] = 4;
            szBuffer [2] = ucPlayerID;
            int iLength = 2;
            unsigned int uiLength = strlen ( szNick );
            for ( unsigned int ui = 0; ui < uiLength; ui++ )
            {
                iLength++;
                szBuffer [iLength] = szNick [ui];
            }
            iLength++;
            szBuffer [iLength] = 0;
            iLength++;
            szBuffer [iLength] = atoi ( strtok ( szIP, "." ) );
            for ( int n = 0; n < 3; n++ )
            {
                iLength++;
                szBuffer [iLength] = atoi ( strtok ( NULL, "." ) );
            }
            iLength++;
            szBuffer [iLength] = 0;
            iLength++;

            for ( ; iCount < m_pSessions->Count (); i++ )
            {
                if ( m_pSessions->IsConnected ( i ) )
                {
                    Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                    iCount++;
                }
            }
        }
    }
}

void CRemoteAdmin::NotifyQuit ( unsigned char ucPlayerID, unsigned char ucReason )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 5;
        szBuffer [2] = ucPlayerID;
        szBuffer [3] = ucReason;

        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                Send ( m_pSessions->GetAddress ( i ), szBuffer, 4 );
                iCount++;
            }
        }
    }
}

void CRemoteAdmin::NotifyChat ( unsigned char ucPlayerID, const char* szText, unsigned char ucType )
{
    if ( m_pSessions )
    {
        char* szBuffer = new char [ strlen ( szText ) + 32 ];
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 3;
        if ( ucPlayerID != -1 )
        {
            szBuffer [2] = ucPlayerID;
        }
        else
        {
            szBuffer [2] = static_cast < char > ( 0xFF );
        }
        szBuffer [3] = ucType;

        int iLength = 4;
        unsigned int uiLength = strlen ( szText );
        for ( unsigned int ui = 0; ui < uiLength; ui++ )
        {
            szBuffer [iLength] = szText [ui];
            iLength++;
        }
        szBuffer [iLength] = 0;
        iLength++;

        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                iCount++;
            }
        }

        delete [] szBuffer;
    }
}

void CRemoteAdmin::NotifyLogin ( unsigned char ucPlayerID, char cLevel, unsigned char ucResult )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 6;
        szBuffer [2] = ucPlayerID;
        szBuffer [3] = ucResult;
        szBuffer [4] = cLevel;

        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                Send ( m_pSessions->GetAddress ( i ), szBuffer, 5 );
                iCount++;
            }
        }
    }
}

void CRemoteAdmin::NotifyMute ( unsigned char ucPlayerID, unsigned char ucAdminID, bool bMuted )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 13;
        szBuffer [2] = ucPlayerID;
        szBuffer [3] = ucAdminID;
        szBuffer [4] = bMuted ? 2 : 3;

        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                Send ( m_pSessions->GetAddress ( i ), szBuffer, 5 );
                iCount++;
            }
        }
    }
}

void CRemoteAdmin::NotifyFreeze ( unsigned char ucPlayerID, unsigned char ucAdminID, bool bFrozen )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 14;
        szBuffer [2] = ucPlayerID;
        szBuffer [3] = ucAdminID;
        szBuffer [4] = bFrozen ? 2 : 3;

        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                Send ( m_pSessions->GetAddress ( i ), szBuffer, 5 );
                iCount++;
            }
        }
    }
}

void CRemoteAdmin::NotifyNick ( unsigned char ucPlayerID, const char* szNick )
{
    if ( m_pSessions )
    {
        char* szBuffer = new char [ strlen ( szNick ) + 32 ];
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 15;
        szBuffer [2] = ucPlayerID;

        int iLength = 3;
        unsigned int uiLength = strlen ( szNick );
        for ( unsigned int ui = 0; ui < uiLength; ui++ )
        {
            szBuffer [iLength] = szNick [ui];
            iLength++;
        }
        szBuffer [iLength] = 0;
        iLength++;

        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                iCount++;
            }
        }

        delete [] szBuffer;
    }
}

void CRemoteAdmin::NotifyDeath ( unsigned char ucPlayerID )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 16;
        szBuffer [2] = ucPlayerID;

        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                Send ( m_pSessions->GetAddress ( i ), szBuffer, 3 );
                iCount++;
            }
        }
    }
}

void CRemoteAdmin::NotifyPrivateMessage ( unsigned char ucFromID, unsigned char ucToID, const char* szText )
{
    if ( m_pSessions )
    {
        char* szBuffer = new char [ strlen ( szText ) + 32 ];
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 17;
        szBuffer [2] = ucFromID;
        szBuffer [3] = ucToID;

        int iLength = 4;
        unsigned int uiLength = strlen ( szText );
        for ( unsigned int ui = 0; ui < uiLength; ui++ )
        {
            szBuffer [iLength] = szText [ui];
            iLength++;
        }
        szBuffer [iLength] = 0;
        iLength++;

        for ( ; iCount < m_pSessions->Count (); i++ )
        {
            if ( m_pSessions->IsConnected ( i ) )
            {
                Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                iCount++;
            }
        }

        delete [] szBuffer;
    }
}

void CRemoteAdmin::ReplyBanIP ( int iID, unsigned char ucResult, char* szIP )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        char* szIP1 = strtok ( szIP, "." );
        char* szIP2 = strtok ( NULL, "." );
        char* szIP3 = strtok ( NULL, "." );
        char* szIP4 = strtok ( NULL, "." );

        unsigned char ucIP1 = atoi ( szIP1 );
        unsigned char ucIP2 = atoi ( szIP2 );
        unsigned char ucIP3 = atoi ( szIP3 );
        unsigned char ucIP4 = atoi ( szIP4 );

        szBuffer [0] = 'm';
        szBuffer [1] = 9;
        szBuffer [2] = ucResult;
        szBuffer [3] = ucIP1;
        szBuffer [4] = ucIP2;
        szBuffer [5] = ucIP3;
        szBuffer [6] = ucIP4;
        Send ( m_pSessions->GetAddress ( iID ), szBuffer, 7 );
    }
}

void CRemoteAdmin::ReplyUnbanIP ( int iID, unsigned char ucResult, char* szIP )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        char* szIP1 = strtok ( szIP, "." );
        char* szIP2 = strtok ( NULL, "." );
        char* szIP3 = strtok ( NULL, "." );
        char* szIP4 = strtok ( NULL, "." );

        unsigned char ucIP1 = atoi ( szIP1 );
        unsigned char ucIP2 = atoi ( szIP2 );
        unsigned char ucIP3 = atoi ( szIP3 );
        unsigned char ucIP4 = atoi ( szIP4 );

        szBuffer [0] = 'm';
        szBuffer [1] = 10;
        szBuffer [2] = ucResult;
        szBuffer [3] = ucIP1;
        szBuffer [4] = ucIP2;
        szBuffer [5] = ucIP3;
        szBuffer [6] = ucIP4;
        Send ( m_pSessions->GetAddress ( iID ), szBuffer, 7 );
    }
}

void CRemoteAdmin::ReplyPrivateMessage ( int iID, unsigned char ucResult, const char* szText, CPlayer* pPlayer )
{
    if ( m_pSessions )
    {
        int i = 0;
        char szBuffer [256] = "";
        szBuffer [0] = 'm';
        szBuffer [1] = 17;
        szBuffer [2] = static_cast < char > ( 0xFF );
        szBuffer [3] = ucResult;

        if ( szText && pPlayer )
        {
            szBuffer [4] = pPlayer->GetID ();
            int iLength = 5;
            unsigned int uiTextLength = strlen ( szText );
            if ( uiTextLength > 0 )
            {
                memcpy ( &szBuffer [iLength], szText, uiTextLength );
                iLength += uiTextLength;
            }
            szBuffer [iLength] = 0;
            iLength++;

            for ( unsigned int uiCount = 0; uiCount < static_cast < unsigned int > ( m_pSessions->Count () ); i++ )
            {
                if ( m_pSessions->IsConnected ( i ) )
                {
                    Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                    uiCount++;
                }
            }
        }
        else
        {
            Send ( m_pSessions->GetAddress ( iID ), szBuffer, 4 );
        }
    }
}

void CRemoteAdmin::NotifyMap ( unsigned short usMap, unsigned char ucResult, bool bBroadcast, int iID )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        int i = 0;
        int iCount = 0;
        szBuffer [0] = 'm';
        szBuffer [1] = 19;
        szBuffer [2] = ucResult;
        *reinterpret_cast < unsigned short* > ( &szBuffer [3] ) = usMap;

        if ( !bBroadcast )
        {
            Send ( m_pSessions->GetAddress ( iID ), szBuffer, 5 );
        }
        else
        {
            for ( ; iCount < m_pSessions->Count (); i++ )
            {
                if ( m_pSessions->IsConnected ( i ) )
                {
                    Send ( m_pSessions->GetAddress ( i ), szBuffer, 5 );
                    iCount++;
                }
            }
        }
    }
}

void CRemoteAdmin::ReplyMute ( int iID, unsigned char ucPlayerID, unsigned char ucResult )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        szBuffer [0] = 'm';
        szBuffer [1] = 13;
        szBuffer [2] = ucPlayerID;
        szBuffer [3] = ucResult;
        Send ( m_pSessions->GetAddress ( iID ), szBuffer, 4 );
    }
}

void CRemoteAdmin::ReplyFreeze ( int iID, unsigned char ucPlayerID, unsigned char ucResult )
{
    if ( m_pSessions )
    {
        char szBuffer [256] = "";
        szBuffer [0] = 'm';
        szBuffer [1] = 14;
        szBuffer [2] = ucPlayerID;
        szBuffer [3] = ucResult;
        Send ( m_pSessions->GetAddress ( iID ), szBuffer, 4 );
    }
}

CRemoteAdminSessions* CRemoteAdmin::GetSessions ( void )
{
    return m_pSessions;
}

void CRemoteAdmin::GetName ( int iID, char* szName )
{
    if ( m_pSessions )
    {
        m_pSessions->GetName ( iID, szName );
    }
}

void CRemoteAdmin::Chat ( int iID, char* szText, bool bLog )
{
    if ( m_pSessions && m_pPlayerManager )
    {
        char szName [256] = "";
        m_pSessions->GetName ( iID, szName );

        if ( bLog )
        {
            CLogger::LogPrintf ( "ADMINCHAT: <Admin> %s: %s\n", szName, szText );
            if ( m_pPlayerManager )
            {
                m_pPlayerManager->BroadcastOnlyJoined ( CPacket60 ( szText, 3 ) );
            }
            NotifyChat ( 0xFF, szText, 1 );
        }
        else
        {
            NotifyChat ( 0xFF, szText, 0 );
        }
    }
}

void CRemoteAdmin::PrivateMessage ( int iID, unsigned char ucPlayerID, char* szText, bool bAnonymous )
{
    RemoveUnprintable ( szText );
    if ( szText && m_pSessions && m_pPlayerManager )
    {
        CPlayer* pPlayer = m_pPlayerManager->Get ( ucPlayerID );
        if ( pPlayer )
        {
            char szName [256] = "";
            GetName ( iID, szName );
            CLogger::LogPrintf ( "ADMINPM: %s to %s: %s\n", szName, pPlayer->GetNick (), szText );

            char szBuffer [256] = "";
            sprintf ( szBuffer, "* PM from Admin: %s", szText );
            if ( bAnonymous )
            {
                pPlayer->Send ( CAdminChatPacket ( 0, szBuffer ) );
                ReplyPrivateMessage ( iID, 1, szText, pPlayer );
            }
            else
            {
                pPlayer->Send ( CAdminChatPacket ( 1, szBuffer ) );
                ReplyPrivateMessage ( iID, 0, szText, pPlayer );
            }
        }
        else
        {
            if ( bAnonymous )
            {
                ReplyPrivateMessage ( iID, 3, NULL, NULL );
            }
            else
            {
                ReplyPrivateMessage ( iID, 2, NULL, NULL );
            }
        }
    }
}

void CRemoteAdmin::Ban ( int iID, unsigned char ucPlayerID )
{
    if ( m_pSessions && m_pPlayerManager )
    {
        CPlayer* pPlayer = m_pPlayerManager->Get ( ucPlayerID );
        if ( pPlayer )
        {
            char szName [256] = "";
            GetName ( iID, szName );
            const char* szNick = pPlayer->GetNick ();
            if ( szNick )
            {
                CLogger::LogPrintf ( "BAN: '%s' banned from server by Remote Admin '%s' (ID: %d)\n", szNick, szName, iID );
                m_pPlayerManager->BroadcastOnlyJoined ( CPacket55 ( 0xFF, pPlayer->GetID () ) );
                NotifyQuit ( pPlayer->GetID (), 2 );

                char szIP [256] = "";
                pPlayer->GetSourceIP ( szIP );
                RemoveUnprintable ( szIP );
                g_pNetServer->AddBan ( szIP );

                pPlayer->DestroyVehicle ();
                delete pPlayer;
            }
        }
    }
}

void CRemoteAdmin::BanIP ( int iID, const char* szIP )
{
    if ( m_pSessions && m_pPlayerManager )
    {
        char szName [256] = "";
        m_pSessions->GetName ( iID, szName );
        if ( !g_pNetServer->IsBanned ( szIP ) )
        {
            CLogger::LogPrintf ( "BAN: '%s' banned from server by Remote Admin '%s' (ID: %d)\n", szIP, szName, iID );
            g_pNetServer->AddBan ( szIP );
            ReplyBanIP ( iID, 0, const_cast < char* > ( szIP ) );
        }
        else
        {
            ReplyBanIP ( iID, 1, const_cast < char* > ( szIP ) );
        }
    }
}

void CRemoteAdmin::UnbanIP ( int iID, const char* szIP )
{
    if ( m_pSessions && m_pPlayerManager )
    {
        char szName [256] = "";
        m_pSessions->GetName ( iID, szName );
        if ( g_pNetServer->IsBanned ( szIP ) )
        {
            CLogger::LogPrintf ( "UNBAN: '%s' unbanned from server by Remote Admin '%s' (ID: %d)\n", szIP, szName, iID );
            g_pNetServer->RemoveBan ( szIP );
            ReplyUnbanIP ( iID, 0, const_cast < char* > ( szIP ) );
        }
        else
        {
            ReplyUnbanIP ( iID, 1, const_cast < char* > ( szIP ) );
        }
    }
}

void CRemoteAdmin::Mute ( int iID, unsigned char ucPlayerID, bool bMute )
{
    if ( m_pSessions && m_pPlayerManager )
    {
        CPlayer* pPlayer = m_pPlayerManager->Get ( ucPlayerID );
        if ( pPlayer )
        {
            char szName [256] = "";
            GetName ( iID, szName );
            const char* szNick = pPlayer->GetNick ();
            if ( szNick )
            {
                if ( bMute )
                {
                    if ( !pPlayer->IsMuted () )
                    {
                        CLogger::LogPrintf ( "MUTE: '%s' muted by Remote Admin '%s' (ID: %d)\n", szNick, szName, iID );
                        m_pPlayerManager->BroadcastOnlyJoined ( CPacket56 ( 0xFE, pPlayer->GetID (), bMute ) );
                        NotifyMute ( pPlayer->GetID (), 0xFE, bMute );
                        pPlayer->SetMuted ( bMute );
                    }
                    else
                    {
                        ReplyMute ( iID, pPlayer->GetID (), 0 );
                    }
                }
                else
                {
                    if ( pPlayer->IsMuted () )
                    {
                        CLogger::LogPrintf ( "UNMUTE: '%s' unmuted by Remote Admin '%s' (ID: %d)\n", szNick, szName, iID );
                        m_pPlayerManager->BroadcastOnlyJoined ( CPacket56 ( 0xFE, pPlayer->GetID (), false ) );
                        NotifyMute ( pPlayer->GetID (), 0xFE, false );
                        pPlayer->SetMuted ( false );
                    }
                    else
                    {
                        ReplyMute ( iID, pPlayer->GetID (), 1 );
                    }
                }
            }
        }
    }
}

void CRemoteAdmin::Freeze ( int iID, unsigned char ucPlayerID, bool bFreeze )
{
    if ( m_pSessions && m_pPlayerManager )
    {
        CPlayer* pPlayer = m_pPlayerManager->Get ( ucPlayerID );
        if ( pPlayer )
        {
            char szName [256] = "";
            GetName ( iID, szName );
            const char* szNick = pPlayer->GetNick ();
            if ( szNick )
            {
                if ( bFreeze )
                {
                    if ( pPlayer->GetVehicle () )
                    {
                        if ( !pPlayer->GetVehicle ()->IsFrozen () )
                        {
                            CLogger::LogPrintf ( "FREEZE: '%s' frozen by Remote Admin '%s' (ID: %d)\n", szNick, szName, iID );
                            m_pPlayerManager->BroadcastOnlyJoined ( CPacket64 ( 0xFE, pPlayer->GetID (), bFreeze ) );
                            NotifyFreeze ( pPlayer->GetID (), 0xFE, bFreeze );
                            pPlayer->GetVehicle ()->SetFrozen ( bFreeze );
                        }
                        else
                        {
                            ReplyFreeze ( iID, pPlayer->GetID (), 0 );
                        }
                    }
                }
                else
                {
                    if ( pPlayer->GetVehicle () )
                    {
                        if ( pPlayer->GetVehicle ()->IsFrozen () )
                        {
                            CLogger::LogPrintf ( "UNFREEZE: '%s' unfrozen by Remote Admin '%s' (ID: %d)\n", szNick, szName, iID );
                            m_pPlayerManager->BroadcastOnlyJoined ( CPacket64 ( 0xFE, pPlayer->GetID (), false ) );
                            NotifyFreeze ( pPlayer->GetID (), 0xFE, false );
                            pPlayer->GetVehicle ()->SetFrozen ( false );
                        }
                        else
                        {
                            ReplyFreeze ( iID, pPlayer->GetID (), 1 );
                        }
                    }
                }
            }
        }
    }
}

void CRemoteAdmin::SetMaxPlayers ( unsigned char ucMaxPlayers )
{
    m_ucMaxPlayers = ucMaxPlayers;
    g_pNetServer->SetMaximumIncomingConnections ( ucMaxPlayers );

    char szBuffer [3] = "";
    szBuffer [0] = 'm';
    szBuffer [1] = 20;
    szBuffer [2] = ucMaxPlayers;

    int i = 0;
    int iCount = 0;
    for ( ; iCount < m_pSessions->Count (); i++ )
    {
        if ( m_pSessions->IsConnected ( i ) )
        {
            Send ( m_pSessions->GetAddress ( i ), szBuffer, 3 );
            iCount++;
        }
    }
}

unsigned char CRemoteAdmin::GetMaxPlayers ( void )
{
    return m_ucMaxPlayers;
}

void CRemoteAdmin::NotifyFinish ( unsigned char ucPlayerID )
{
    char szBuffer [3] = "";
    szBuffer [0] = 'm';
    szBuffer [1] = 21;
    szBuffer [2] = ucPlayerID;

    int i = 0;
    int iCount = 0;
    for ( ; iCount < m_pSessions->Count (); i++ )
    {
        if ( m_pSessions->IsConnected ( i ) )
        {
            Send ( m_pSessions->GetAddress ( i ), szBuffer, 3 );
            iCount++;
        }
    }
}

void CRemoteAdmin::NotifySpawn ( unsigned char ucPlayerID )
{
    char szBuffer [3] = "";
    szBuffer [0] = 'm';
    szBuffer [1] = 23;
    szBuffer [2] = ucPlayerID;

    int i = 0;
    int iCount = 0;
    for ( ; iCount < m_pSessions->Count (); i++ )
    {
        if ( m_pSessions->IsConnected ( i ) )
        {
            Send ( m_pSessions->GetAddress ( i ), szBuffer, 3 );
            iCount++;
        }
    }
}

void CRemoteAdmin::SendMapList ( bool bBroadcast, int iID )
{
    if ( m_pSessions )
    {
        char szBuffer [4096] = "";
        if ( m_pMapList )
        {
            unsigned int uiMap = 0;
            int iLength = 0;
            szBuffer [iLength++] = 'm';
            szBuffer [iLength++] = 18;
            szBuffer [iLength++] = 0;
            if ( !bBroadcast )
            {
                Send ( m_pSessions->GetAddress ( iID ), szBuffer, iLength );
            }
            else
            {
                int i = 0;
                int iCount = 0;
                for ( ; iCount < m_pSessions->Count (); i++ )
                {
                    if ( m_pSessions->IsConnected ( i ) )
                    {
                        Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                        iCount++;
                    }
                }
            }

            for ( ; uiMap < m_pMapList->Count (); uiMap++ )
            {
                if ( m_pMapList->Get ( uiMap ) )
                {
                    memset ( szBuffer, 0, iLength );
                    iLength = 0;
                    szBuffer [iLength++] = 'm';
                    szBuffer [iLength++] = 18;
                    szBuffer [iLength++] = 1;
                    *reinterpret_cast < unsigned short* > ( &szBuffer [iLength] ) = static_cast < unsigned short > ( uiMap );
                    iLength += 2;

                    const char* szName = m_pMapList->Get ( uiMap )->GetName ();
                    if ( szName )
                    {
                        unsigned int ui = 0;
                        unsigned int uiLength = strlen ( szName );
                        for ( ; ui < uiLength; ui++ )
                        {
                            if ( szName [ui] )
                            {
                                szBuffer [iLength++] = szName [ui];
                            }
                        }
                        szBuffer [iLength++] = 0;
                    }

                    if ( !bBroadcast )
                    {
                        Send ( m_pSessions->GetAddress ( iID ), szBuffer, iLength );
                    }
                    else
                    {
                        int i = 0;
                        int iCount = 0;
                        for ( ; iCount < m_pSessions->Count (); i++ )
                        {
                            if ( m_pSessions->IsConnected ( i ) )
                            {
                                Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                                iCount++;
                            }
                        }
                    }
                }
            }

            memset ( szBuffer, 0, iLength );
            iLength = 0;
            szBuffer [iLength++] = 'm';
            szBuffer [iLength++] = 18;
            szBuffer [iLength++] = 2;
            if ( !bBroadcast )
            {
                Send ( m_pSessions->GetAddress ( iID ), szBuffer, iLength );
            }
            else
            {
                int i = 0;
                int iCount = 0;
                for ( ; iCount < m_pSessions->Count (); i++ )
                {
                    if ( m_pSessions->IsConnected ( i ) )
                    {
                        Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                        iCount++;
                    }
                }
            }
        }
    }
}

void CRemoteAdmin::Kick ( int iID, unsigned char ucPlayerID )
{
    if ( m_pSessions && m_pPlayerManager )
    {
        CPlayer* pPlayer = m_pPlayerManager->Get ( ucPlayerID );
        if ( pPlayer )
        {
            char szName [256] = "";
            GetName ( iID, szName );
            const char* szNick = pPlayer->GetNick ();
            if ( szNick )
            {
                CLogger::LogPrintf ( "KICK: '%s' kicked from server by Remote Admin '%s' (ID: %d)\n", szNick, szName, iID );
                m_pPlayerManager->BroadcastOnlyJoined ( CPacket54 ( 0xFF, pPlayer->GetID () ) );
                NotifyQuit ( pPlayer->GetID (), 1 );
                pPlayer->DestroyVehicle ();
                delete pPlayer;
            }
        }
    }
}

void CRemoteAdmin::SendPlayerPings ( void )
{
    if ( m_pSessions && m_pPlayerManager )
    {
        char szBuffer [1024] = "";
        szBuffer [0] = 'm';
        szBuffer [1] = 22;
        int iLength = 2;

        list < CPlayer* > ::iterator iter;
        for ( iter = m_pPlayerManager->IterBegin (); iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CPlayer* pPlayer = *iter;
            if ( pPlayer->IsJoined () )
            {
                unsigned char ucPing;
                unsigned int uiPing = pPlayer->GetPing ();
                if ( uiPing > 999 && uiPing == 0 )
                {
                    ucPing = 0xFF;
                }
                else
                {
                    ucPing = uiPing / 4;
                }

                szBuffer [iLength] = pPlayer->GetID ();
                iLength++;
                szBuffer [iLength] = ucPing;
                iLength++;
            }
        }
        szBuffer [iLength] = static_cast < char > ( 0xFF );
        iLength++;

        if ( iLength != 3 && iLength > 3 )
        {
            int i = 0;
            int iCount = 0;
            for ( ; iCount < m_pSessions->Count (); i++ )
            {
                if ( m_pSessions->IsConnected ( i ) )
                {
                    Send ( m_pSessions->GetAddress ( i ), szBuffer, iLength );
                    iCount++;
                }
            }
        }
    }
}

void CRemoteAdmin::ResetFailures ( const char* szIP )
{
    list < SRemoteAdminFailure* > ::iterator iter = m_Failures.begin ();
    for ( ; iter != m_Failures.end (); iter++ )
    {
        SRemoteAdminFailure* pFailure = *iter;
        if ( strcmp ( pFailure->szIP, szIP ) == 0 )
        {
            pFailure->ucAttempts = 0;
        }
    }
}

CRemoteAdmin::~CRemoteAdmin ( void )
{
    if ( m_bListening )
    {
        closesocket ( m_Socket );
        m_bListening = false;
    }

    if ( m_pSessions )
    {
        delete m_pSessions;
    }

    list < SRemoteAdminFailure* > ::iterator iter = m_Failures.begin ();
    for ( ; iter != m_Failures.end (); iter++ )
    {
        delete *iter;
    }
    m_Failures.clear ();
}

void CRemoteAdmin::PulsePings ( void )
{
    if ( m_pSessions )
    {
        int iTime = time ( NULL );
        if ( iTime >= m_iLastPing + 2 )
        {
            m_iLastPing = iTime;

            char szBuffer [256] = "";
            szBuffer [0] = 'm';
            szBuffer [1] = 2;

            int i = 0;
            int iCount = 0;
            for ( ; iCount < m_pSessions->Count (); i++ )
            {
                if ( m_pSessions->IsConnected ( i ) )
                {
                    if ( m_pSessions->GetPings ( i ) < 4 )
                    {
                        m_pSessions->AddPing ( i );
                        Send ( m_pSessions->GetAddress ( i ), szBuffer, 2 );
                    }
                    else
                    {
                        char szName [256] = "";
                        m_pSessions->GetName ( i, szName );
                        CLogger::LogPrintf ( "ADMINQUIT: '%s' timed out from Remote Administration (ID: %d)\n", szName, i );

                        szBuffer [0] = 'm';
                        szBuffer [1] = 1;
                        szBuffer [2] = 3;
                        Send ( m_pSessions->GetAddress ( i ), szBuffer, 3 );
                        m_pSessions->Remove ( i );
                    }
                    iCount++;
                }
            }

            SendPlayerPings ();
        }
    }
}

CRemoteAdmin::CRemoteAdmin ( int iPort, CGame* pGame, CPlayerManager* pPlayerManager, CMapList* pMapList, CRace* pRace, bool bShutdownEnabled, bool* pbQuit, bool bPasswordEnabled, char* szServerPassword, const char* szPassword, unsigned char ucMaxPlayers )
{
    char szBuffer [256];

    m_pGame = pGame;
    m_pPlayerManager = pPlayerManager;
    m_pMapList = pMapList;
    m_pRace = pRace;
    m_bPasswordEnabled = bPasswordEnabled;
    m_szPassword = szPassword;
    m_szServerPassword = szServerPassword;
    m_pbQuit = pbQuit;
    m_ucMaxPlayersLimit = ucMaxPlayers;
    m_ucMaxPlayers = ucMaxPlayers;
    m_bShutdownPending = false;
    m_bShutdownEnabled = bShutdownEnabled;
    m_bListening = false;
    m_iBytesReceived = 0;
    m_iBytesSent = 0;
    m_iPort = 0;
    m_iLastPing = time ( NULL );

    m_pSessions = new CRemoteAdminSessions;
    if ( Listen ( iPort, NULL ) && m_pSessions )
    {
        CLogger::LogPrintf ( "Administration access successfully started on port %d\n", iPort );
    }
}

void CRemoteAdmin::AddFailure ( const char* szIP )
{
    bool bFound = false;
    list < SRemoteAdminFailure* > ::iterator iter = m_Failures.begin ();
    for ( ; iter != m_Failures.end (); iter++ )
    {
        if ( strcmp ( (*iter)->szIP, szIP ) == 0 )
        {
            bFound = true;
            (*iter)->ucAttempts++;
            if ( (*iter)->ucAttempts >= 3 )
            {
                if ( !g_pNetServer->IsBanned ( szIP ) )
                {
                    g_pNetServer->AddBan ( szIP );
                }
            }
        }
    }

    if ( !bFound )
    {
        SRemoteAdminFailure* pFailure = new SRemoteAdminFailure;
        strcpy ( pFailure->szIP, szIP );
        pFailure->ucAttempts = 1;
        m_Failures.push_back ( pFailure );
    }
}

void CRemoteAdmin::ProcessMessage ( sockaddr_in* pAddress, char* szMessage )
{
    if ( m_pSessions )
    {
        int iID = m_pSessions->GetID ( pAddress );
        if ( szMessage [0] == 0 && iID == -1 )
        {
            char szName [256] = "";
            char szReply [4096] = "";
            int iLength;
            if ( szMessage [1] == 2 )
            {
                char* szText = &szMessage [2];
                if ( szText [0] != '|' && strlen ( szText ) > 1 )
                {
                    char* szPassword = strtok ( szText, "|" );
                    char* szNick = strtok ( NULL, "|" );
                    RemoveUnprintable ( szNick );
                    if ( !szNick )
                    {
                        strcpy ( szName, "Admin" );
                    }
                    else
                    {
                        strcpy ( szName, szNick );
                    }

                    if ( g_pNetServer->IsBanned ( inet_ntoa ( pAddress->sin_addr ) ) )
                    {
                        CLogger::LogPrintf ( "ADMINJOIN: '%s' failed to connect to Remote Administration - IP is banned (IP Address: %s)\n", szName, inet_ntoa ( pAddress->sin_addr ) );
                        szReply [0] = 'm';
                        szReply [1] = 1;
                        szReply [2] = 5;
                        iLength = 3;
                    }
                    else if ( m_pSessions->CountName ( szName ) > 0 )
                    {
                        CLogger::LogPrintf ( "ADMINJOIN: '%s' failed to connect to Remote Administration - Username in use (IP Address: %s)\n", szName, inet_ntoa ( pAddress->sin_addr ) );
                        szReply [0] = 'm';
                        szReply [1] = 1;
                        szReply [2] = 6;
                        iLength = 3;
                    }
                    else if ( m_szPassword && szPassword && m_pSessions->CountIP ( inet_ntoa ( pAddress->sin_addr ) ) < 3 )
                    {
                        if ( strcmp ( szPassword, m_szPassword ) == 0 )
                        {
                            ResetFailures ( inet_ntoa ( pAddress->sin_addr ) );

                            szReply [0] = 'm';
                            szReply [1] = 0;
                            szReply [2] = m_ucMaxPlayersLimit;
                            szReply [3] = m_ucMaxPlayers;
                            iLength = 4;

                            int iPlayers = 0;
                            list < CPlayer* > ::iterator iter;
                            for ( iter = m_pPlayerManager->IterBegin (); iter != m_pPlayerManager->IterEnd (); iter++ )
                            {
                                CPlayer* pPlayer = *iter;
                                if ( pPlayer && pPlayer->IsJoined () )
                                {
                                    if ( iPlayers == 0 )
                                    {
                                        szReply [iLength] = static_cast < char > ( 0xFF );
                                        iLength++;
                                        iPlayers = 1;
                                    }

                                    const char* szNick = pPlayer->GetNick ();
                                    szReply [iLength] = pPlayer->GetID ();
                                    iLength++;
                                    szReply [iLength] = pPlayer->GetAdminLevel ();
                                    iLength++;
                                    szReply [iLength] = !pPlayer->IsMuted ();
                                    iLength++;
                                    if ( pPlayer->GetVehicle () && pPlayer->GetVehicle ()->IsFrozen () )
                                    {
                                        szReply [iLength] = 0;
                                        printf ( "asd\n" );
                                    }
                                    else
                                    {
                                        szReply [iLength] = 1;
                                    }
                                    iLength++;

                                    char szIP [22] = "";
                                    unsigned short usPort = 0;
                                    g_pNetServer->GetPlayerIP ( const_cast < NetServerPlayerID& > ( pPlayer->GetSocket () ), szIP, &usPort );
                                    szReply [iLength] = atoi ( strtok ( szIP, "." ) );
                                    for ( int n = 0; n < 3; n++ )
                                    {
                                        iLength++;
                                        szReply [iLength] = atoi ( strtok ( NULL, "." ) );
                                    }
                                    iLength++;

                                    unsigned int uiLength = strlen ( szNick );
                                    for ( unsigned int ui = 0; ui < uiLength; ui++ )
                                    {
                                        szReply [iLength] = szNick [ui];
                                        iLength++;
                                    }
                                    szReply [iLength] = static_cast < char > ( 0xFF );
                                    iLength++;
                                }
                            }
                            szReply [iLength] = 0;
                            iLength++;

                            m_pSessions->Add ( pAddress, szName );
                            char* szIP = inet_ntoa ( pAddress->sin_addr );
                            CLogger::LogPrintf ( "ADMINJOIN: '%s' connected to Remote Administration (IP Address: %s <> ID: %d)\n", szName, szIP, m_pSessions->GetID ( pAddress ) );
                        }
                        else
                        {
                            CLogger::LogPrintf ( "ADMINJOIN: '%s' failed to connect to Remote Administration - Incorrect password (IP Address: %s)\n", szName, inet_ntoa ( pAddress->sin_addr ) );
                            szReply [0] = 'm';
                            szReply [1] = 1;
                            szReply [2] = 1;
                            iLength = 3;
                            AddFailure ( inet_ntoa ( pAddress->sin_addr ) );
                        }
                    }
                    else
                    {
                        szReply [0] = 'm';
                        szReply [1] = 1;
                        szReply [2] = 4;
                        iLength = 3;
                    }
                }
                else
                {
                    szReply [0] = 'm';
                    szReply [1] = 1;
                    szReply [2] = 1;
                    iLength = 3;
                }
            }
            else
            {
                szReply [0] = 'm';
                szReply [1] = 1;
                szReply [2] = 7;
                iLength = 3;
            }

            if ( iLength )
            {
                Send ( pAddress, szReply, iLength );
                int iNewID = m_pSessions->GetID ( pAddress );
                if ( iNewID != -1 )
                {
                    SendMapList ( false, iNewID );
                }
            }
        }
        else if ( iID != -1 )
        {
            if ( szMessage [0] == 1 )
            {
                char szReply [256] = "";
                char szName [20] = "";
                m_pSessions->GetName ( iID, szName );
                CLogger::LogPrintf ( "ADMINQUIT: '%s' disconnected from Remote Administration (ID: %d)\n", szName, iID );
                szReply [0] = 'm';
                szReply [1] = 1;
                szReply [2] = 0;
                Send ( pAddress, szReply, 3 );
                m_pSessions->Remove ( iID );
            }
            else if ( szMessage [0] == 2 )
            {
                m_pSessions->ResetPings ( iID );
            }

            if ( GetTime () > m_pSessions->GetLastAction ( iID ) + 300 )
            {
                if ( szMessage [0] == 3 )
                {
                    szMessage++;
                    int iLength = strlen ( szMessage );
                    if ( iLength )
                    {
                        char szText [256] = "";
                        memcpy ( szText, szMessage, 128 );
                        RemoveUnprintable ( szText );
                        iLength = strlen ( szText );
                        if ( iLength )
                        {
                            Chat ( iID, szText, true );
                            m_pSessions->SetLastAction ( iID, GetTime () );
                        }
                    }
                }
                else if ( szMessage [0] == 7 )
                {
                    if ( szMessage [1] >= 0 )
                    {
                        Kick ( iID, szMessage [1] );
                        m_pSessions->SetLastAction ( iID, GetTime () );
                    }
                }
                else if ( szMessage [0] == 8 )
                {
                    if ( szMessage [1] >= 0 )
                    {
                        Ban ( iID, szMessage [1] );
                        m_pSessions->SetLastAction ( iID, GetTime () );
                    }
                }
                else if ( szMessage [0] == 9 )
                {
                    if ( szMessage [1] >= 0 )
                    {
                        char* szIP = &szMessage [1];
                        char szTemp [256];
                        int i = 0;
                        while ( szMessage [i + 1] > 31 && szMessage [i + 1] < 58 && i < 256 && szMessage [i + 1] != 0 )
                        {
                            szTemp [i] = szMessage [i + 1];
                            i++;
                        }

                        if ( i > 0 )
                        {
                            char* szIP1 = strtok ( szIP, "." );
                            char* szIP2 = strtok ( NULL, "." );
                            char* szIP3 = strtok ( NULL, "." );
                            char* szIP4 = strtok ( NULL, "." );
                            if ( !szIP1 || !szIP2 || !szIP3 || !szIP4 )
                            {
                                return;
                            }

                            char szNumbers [255] = "1234567890\n\0";
                            if ( szIP1 [0] != '*' )
                            {
                                if ( strspn ( szIP1, szNumbers ) != strlen ( szIP1 ) )
                                {
                                    return;
                                }
                                if ( atoi ( szIP1 ) > 255 || atoi ( szIP1 ) < 0 )
                                {
                                    return;
                                }
                            }
                            if ( szIP2 [0] != '*' )
                            {
                                if ( strspn ( szIP2, szNumbers ) != strlen ( szIP2 ) )
                                {
                                    return;
                                }
                                if ( atoi ( szIP2 ) > 255 || atoi ( szIP2 ) < 0 )
                                {
                                    return;
                                }
                            }
                            if ( szIP3 [0] != '*' )
                            {
                                if ( strspn ( szIP3, szNumbers ) != strlen ( szIP3 ) )
                                {
                                    return;
                                }
                                if ( atoi ( szIP3 ) > 255 || atoi ( szIP3 ) < 0 )
                                {
                                    return;
                                }
                            }
                            if ( szIP4 [0] != '*' )
                            {
                                if ( strspn ( szIP4, szNumbers ) != strlen ( szIP4 ) )
                                {
                                    return;
                                }
                                if ( atoi ( szIP4 ) > 255 || atoi ( szIP4 ) < 0 )
                                {
                                    return;
                                }
                            }

                            char szFullIP [256] = "";
                            sprintf ( szFullIP, "%s.%s.%s.%s", szIP1, szIP2, szIP3, szIP4 );
                            BanIP ( iID, szFullIP );
                        }
                    }
                    m_pSessions->SetLastAction ( iID, GetTime () );
                }
                else if ( szMessage [0] == 10 )
                {
                    if ( szMessage [1] >= 0 )
                    {
                        char* szIP = &szMessage [1];
                        char szTemp [256];
                        int i = 0;
                        while ( szMessage [i + 1] > 31 && szMessage [i + 1] < 58 && i < 256 && szMessage [i + 1] != 0 )
                        {
                            szTemp [i] = szMessage [i + 1];
                            i++;
                        }

                        if ( i > 0 )
                        {
                            char* szIP1 = strtok ( szIP, "." );
                            char* szIP2 = strtok ( NULL, "." );
                            char* szIP3 = strtok ( NULL, "." );
                            char* szIP4 = strtok ( NULL, "." );
                            if ( !szIP1 || !szIP2 || !szIP3 || !szIP4 )
                            {
                                return;
                            }

                            char szNumbers [255] = "1234567890\n\0";
                            if ( szIP1 [0] != '*' )
                            {
                                if ( strspn ( szIP1, szNumbers ) != strlen ( szIP1 ) )
                                {
                                    return;
                                }
                                if ( atoi ( szIP1 ) > 255 || atoi ( szIP1 ) < 0 )
                                {
                                    return;
                                }
                            }
                            if ( szIP2 [0] != '*' )
                            {
                                if ( strspn ( szIP2, szNumbers ) != strlen ( szIP2 ) )
                                {
                                    return;
                                }
                                if ( atoi ( szIP2 ) > 255 || atoi ( szIP2 ) < 0 )
                                {
                                    return;
                                }
                            }
                            if ( szIP3 [0] != '*' )
                            {
                                if ( strspn ( szIP3, szNumbers ) != strlen ( szIP3 ) )
                                {
                                    return;
                                }
                                if ( atoi ( szIP3 ) > 255 || atoi ( szIP3 ) < 0 )
                                {
                                    return;
                                }
                            }
                            if ( szIP4 [0] != '*' )
                            {
                                if ( strspn ( szIP4, szNumbers ) != strlen ( szIP4 ) )
                                {
                                    return;
                                }
                                if ( atoi ( szIP4 ) > 255 || atoi ( szIP4 ) < 0 )
                                {
                                    return;
                                }
                            }

                            char szFullIP [256] = "";
                            sprintf ( szFullIP, "%s.%s.%s.%s", szIP1, szIP2, szIP3, szIP4 );
                            UnbanIP ( iID, szFullIP );
                        }
                    }
                    m_pSessions->SetLastAction ( iID, GetTime () );
                }
                else if ( szMessage [0] == 11 )
                {
                    char szReply [256] = "";
                    char szName [256] = "";
                    m_pSessions->GetName ( iID, szName );
                    if ( m_bPasswordEnabled )
                    {
                        szMessage++;
                        int iLength = strlen ( szMessage );
                        if ( iLength )
                        {
                            char szPassword [256] = "";
                            memcpy ( szPassword, szMessage, 20 );
                            RemoveUnprintable ( szPassword );
                            iLength = strlen ( szPassword );
                            if ( iLength )
                            {
                                CLogger::LogPrintf ( "PASSWORD_CHANGE: Server password changed to '%s' by Remote Admin '%s' (ID: %d)\n", szPassword, szName, iID );
                                sprintf ( m_szServerPassword, "%s", szPassword );
                                szReply [2] = 0;
                            }
                            else
                            {
                                CLogger::LogPrintf ( "PASSWORD_CHANGE: Server password change attempt failed by Remote Admin'%s' (ID: %d)\n", szName, iID );
                                szReply [2] = 1;
                            }
                        }
                        else
                        {
                            CLogger::LogPrintf ( "PASSWORD_CHANGE: Server password change attempt failed by Remote Admin '%s' (ID: %d)\n", szName, iID );
                            szReply [2] = 1;
                        }
                    }
                    else
                    {
                        CLogger::LogPrintf ( "PASSWORD_CHANGE: Server password change attempt failed by Remote Admin '%s' - Password disabled (ID: %d)\n", szName, iID );
                        szReply [2] = 2;
                    }
                    szReply [0] = 'm';
                    szReply [1] = 11;
                    Send ( pAddress, szReply, 3 );
                    m_pSessions->SetLastAction ( iID, GetTime () );
                }
                else if ( szMessage [0] == 12 )
                {
                    char szReply [256] = "";
                    char szName [256] = "";
                    m_pSessions->GetName ( iID, szName );
                    if ( m_bShutdownEnabled )
                    {
                        if ( m_bShutdownPending )
                        {
                            if ( m_pSessions->GetShutdownTime ( iID ) + 5 > time ( NULL ) && m_pSessions->IsShutdownRequested ( iID ) )
                            {
                                CLogger::LogPrintf ( "SERVER_SHUTDOWN: Server shutdown confirmed by Remote Admin '%s' (ID: %d)\n", szName, iID );
                                if ( m_pPlayerManager )
                                {
                                    m_pPlayerManager->BroadcastOnlyJoined ( CPacket66 () );
                                }
                                szReply [0] = 'm';
                                szReply [1] = 12;
                                szReply [2] = 0;
                                Send ( pAddress, szReply, 3 );
                                *m_pbQuit = true;
                            }
                            else
                            {
                                m_bShutdownPending = false;
                                m_pSessions->SetLastAction ( iID, GetTime () );
                                m_pSessions->SetShutdownRequested ( iID, false );
                            }
                            return;
                        }
                        else
                        {
                            CLogger::LogPrintf ( "SERVER_SHUTDOWN: Server shutdown initiated by Remote Admin '%s'. Waiting 5 seconds for confirmation... (ID: %d)\n", szName, iID );
                            m_pSessions->SetShutdownTime ( iID, time ( NULL ) );
                            m_pSessions->SetShutdownRequested ( iID, true );
                            m_bShutdownPending = true;
                            szReply [0] = 'm';
                            szReply [1] = 12;
                            szReply [2] = 1;
                        }
                    }
                    else
                    {
                        CLogger::LogPrintf ( "SERVER_SHUTDOWN: Server shutdown attempt failed by Remote Admin '%s' - Shutdown disabled (ID: %d)\n", szName, iID );
                        szReply [0] = 'm';
                        szReply [1] = 12;
                        szReply [2] = 2;
                        m_pSessions->SetLastAction ( iID, GetTime () );
                    }
                    Send ( pAddress, szReply, 3 );
                }
                else if ( szMessage [0] == 13 )
                {
                    if ( szMessage [1] >= 0 && szMessage [2] >= 0 )
                    {
                        if ( szMessage [2] == 0 )
                        {
                            Mute ( iID, szMessage [1], true );
                        }
                        else
                        {
                            Mute ( iID, szMessage [1], false );
                        }
                        m_pSessions->SetLastAction ( iID, GetTime () );
                    }
                }
                else if ( szMessage [0] == 14 )
                {
                    if ( szMessage [1] >= 0 && szMessage [2] >= 0 )
                    {
                        if ( szMessage [2] == 0 )
                        {
                            Freeze ( iID, szMessage [1], true );
                        }
                        else
                        {
                            Freeze ( iID, szMessage [1], false );
                        }
                        m_pSessions->SetLastAction ( iID, GetTime () );
                    }
                }
                else if ( szMessage [0] == 19 )
                {
                    if ( m_pMapList )
                    {
                        unsigned short usMap = *reinterpret_cast < unsigned short* > ( &szMessage [1] );
                        char szName [256] = "";
                        m_pSessions->GetName ( iID, szName );
                        CMapListItem* pItem = m_pMapList->Get ( usMap );
                        if ( pItem && m_pRace )
                        {
                            m_pGame->CancelMapCountdown ();
                            m_pRace->Stop ( false );
                            if ( m_pPlayerManager->Count () > 0 )
                            {
                                if ( m_pRace->Start ( pItem->GetName () ) )
                                {
                                    CLogger::LogPrintf ( "MAPS: Remote Admin '%s' started map '%s' (ID: %d)\n", szName, pItem->GetName (), iID );
                                    NotifyMap ( usMap, 0, true, -1 );
                                }
                                else
                                {
                                    CLogger::ErrorPrintf ( "Starting map '%s' failed. There is one or more errors in the .map file!\n", pItem->GetName () );
                                    NotifyMap ( usMap, 1, false, iID );
                                }
                            }
                            else
                            {
                                NotifyMap ( usMap, 2, false, iID );
                            }
                        }
                    }
                    m_pSessions->SetLastAction ( iID, GetTime () );
                }
                else if ( szMessage [0] == 20 )
                {
                    char szReply [256] = "";
                    char szName [256] = "";
                    m_pSessions->GetName ( iID, szName );
                    if ( szMessage [1] <= m_ucMaxPlayersLimit && szMessage [1] > 0 )
                    {
                        CLogger::LogPrintf ( "MAX_PLAYERS: Max players set to '%d' by Remote Admin '%s' (ID: %d)\n", szMessage [1], szName, iID );
                        SetMaxPlayers ( szMessage [1] );
                    }
                    else
                    {
                        CLogger::LogPrintf ( "MAX_PLAYERS: Remote Admin '%s' failed to set the Max Players to '%d' (ID: %d)\n", szName, szMessage [1], iID );
                        szReply [0] = 'm';
                        szReply [1] = 20;
                        szReply [2] = 0;
                        Send ( pAddress, szReply, 3 );
                    }
                    m_pSessions->SetLastAction ( iID, GetTime () );
                }
                else if ( szMessage [0] == 17 )
                {
                    char* szText = &szMessage [3];
                    int iLength = strlen ( szText );
                    if ( iLength )
                    {
                        if ( szMessage [1] == 0 )
                        {
                            PrivateMessage ( iID, szMessage [2], szText, false );
                        }
                        else
                        {
                            PrivateMessage ( iID, szMessage [2], szText, true );
                        }
                    }
                }
            }
        }
    }
}
