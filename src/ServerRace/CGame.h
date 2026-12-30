/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CGame.h
*  PURPOSE:     The running server
*
*****************************************************************************/

#ifndef __CGAME_H
#define __CGAME_H

#include "CConnectHistory.h"

class CAntiCheat;
class CASE;
class CMapListItem;
class CMapRandomizer;
class CPacket5;
class CPacket22;
class CPacket29;
class CPacket48;
class CPacket51;
class CPacket53;
class CAdminChatPacket;
class CConsoleTextPacket;
class CKeysyncPacket;
class CPacketTranslator;
class CPlayerChangeNickPacket;
class CPlayerJoinDataPacket;
class CPlayerTextPacket;
class CRace;
class CRemoteAdmin;
class CVehiclePuresyncPacket;

class CGame
{
    friend class CRace;

public:
                            CGame                       ( void );
                            ~CGame                      ( void );

    bool                    Start                       ( void );
    void                    DoPulse                     ( void );
    bool                    IsFinished                  ( void );
    void                    HandleInput                 ( char* szText );
    void                    GetTag                      ( char* szBuffer, int iLength );

    void                    StartMapCountdown           ( unsigned long ulTime, bool bAnnounce, bool bVote, unsigned char ucType, unsigned char ucPlayerID );
    void                    StartForcedMapCountdown     ( const char* szMap, unsigned long ulTime, bool bAnnounce );
    void                    CancelMapCountdown          ( void );
    bool                    StartMap                    ( CMapListItem* pMap );
    bool                    StartMap                    ( const char* szMap );

    static bool             StaticProcessPacket         ( unsigned char ucPacketID, NetServerPlayerID& Socket, NetServerBitStreamInterface& BitStream );
    static BOOL WINAPI      ConsoleControlHandler       ( DWORD dwControlType );
    void                    Join                        ( CPlayer* pPlayer );

private:
    bool                    ProcessPacket               ( CPacket& Packet );

    void                    StartNomination             ( bool bIncludeLastMap );
    void                    FinishNomination            ( void );

    void                    PulsePings                  ( void );
    void                    PulseVotes                  ( void );
    void                    PulseMapCountdown           ( void );

    void                    Packet_JoinData             ( CPlayerJoinDataPacket& Packet );
    void                    Packet_Join                 ( CPacket22& Packet );
    void                    Packet_Death                ( CPacket29& Packet );
    void                    Packet_ChangeNick           ( CPlayerChangeNickPacket& Packet );
    void                    Packet_Quit                 ( CPacket5& Packet );
    void                    Packet_Chat                 ( CConsoleTextPacket& Packet );
    void                    Packet_PrivateMessage       ( CPlayerTextPacket& Packet );
    void                    Packet_VehiclePuresync      ( CVehiclePuresyncPacket& Packet );
    void                    Packet_Keysync              ( CKeysyncPacket& Packet );
    void                    Packet_VoteCommand          ( CPacket48& Packet );
    void                    Packet_Vote                 ( CPacket51& Packet );
    void                    Packet_AdminCommand         ( CAdminChatPacket& Packet );
    void                    Packet_AdminLogin           ( CPacket53& Packet );

    CAntiCheat*             m_pAntiCheat;
    CMapVote*               m_pMapVote;
    CMainConfig*            m_pMainConfig;
    CPlayerManager*         m_pPlayerManager;
    CVehicleManager*        m_pVehicleManager;
    CPacketTranslator*      m_pPacketTranslator;
    CRace*                  m_pRace;
    CMapList*               m_pMapList;
    CMapRandomizer*         m_pMapRandomizer;
    CVoteManager*           m_pVoteManager;
    CConsoleCommands*       m_pConsoleCommands;
    CRemoteAdmin*           m_pRemoteAdmin;
    CConnectHistory         m_ConnectHistory;
    CASE*                   m_pASE;
    int                     m_iNextPings;
    unsigned char           m_ucLastPingPlayer;
    char*                   m_szVoteMap;
    bool                    m_bNomination;
    bool                    m_bMapForced;
    bool                    m_bVote;
    char                    m_szForcedMap [65];
    unsigned long           m_ulNextMapTime;
    int                     m_iMapListTime;
    char*                   m_szServerPassword;
    bool                    m_bFinished;
    unsigned long           m_ulLastVoteTime;
};

#endif
