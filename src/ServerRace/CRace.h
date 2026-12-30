/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CRace.h
*  PURPOSE:     The race that is played on the current map
*
*****************************************************************************/

#ifndef __CRACE_H
#define __CRACE_H

class CGame;
class CRemoteAdmin;

class CRace
{
public:
                            CRace                       ( CGame* pGame, CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager, CMapList* pMapList, CMainConfig* pMainConfig );
                            ~CRace                      ( void );

    void                    RemovePlayer                ( CPlayer* pPlayer );
    void                    SetRemoteAdmin              ( CRemoteAdmin* pRemoteAdmin );

    bool                    CanStart                    ( const char* szMap );
    bool                    Start                       ( const char* szMap );
    void                    Stop                        ( bool bBroadcast );
    bool                    IsStarted                   ( void );

    void                    Join                        ( CPlayer* pPlayer );
    void                    DoPulse                     ( void );
    bool                    ProcessPacket               ( CPacket& Packet );

    bool                    IsAnyoneFinished            ( bool bIncludeDead );
    unsigned int            CountFinished               ( bool bIncludeDead );
    unsigned int            CountUnfinished             ( bool bIncludeDead );
    bool                    IsEveryoneFinished          ( bool bIncludeDead );
    CPlayer*                GetFirstAlive               ( void );
    unsigned long           GetTimeToRespawn            ( CPlayer* pPlayer );

private:
    unsigned long           StartTimeLimit              ( void );
    void                    DoMapPulse                  ( void );
    void                    PulseTimedRespawns          ( void );
    void                    RespawnAll                  ( void );
    void                    PulsePickups                ( unsigned long ulTime );
    void                    PulseRespawnSpeeds          ( unsigned long ulTime );
    bool                    UpdateRanks                 ( void );
    void                    RespawnPlayer               ( CPlayer* pPlayer );

    void                    Packet_PickupHit            ( CPickupHitPacket& Packet );
    void                    Packet_Checkpoint           ( CPacket& Packet );

    CGame*                  m_pGame;
    CPlayerManager*         m_pPlayerManager;
    CVehicleManager*        m_pVehicleManager;
    CMapList*               m_pMapList;
    CMainConfig*            m_pMainConfig;
    CRemoteAdmin*           m_pRemoteAdmin;
    bool                    m_bStarted;
    bool                    m_bGo;
    unsigned long           m_ulStartTime;
    unsigned long           m_ulNextRespawn;

public:
    CMap*                   m_pMap;

private:
    unsigned long           m_ulNextRankUpdate;
    unsigned char           m_ucFinished;
    unsigned long           m_ulNextPulse;

public:
    unsigned long           m_ulEndTime;

private:
    bool                    m_bEndAnnounced;

public:
    char                    m_szLastMap [65];
};

#endif
