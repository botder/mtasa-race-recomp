/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPlayer.h
*  PURPOSE:     Player class
*
*****************************************************************************/

#ifndef __CPLAYER_H
#define __CPLAYER_H

#include "CAntiCheatDefinitions.h"
#include "CKeys.h"
#include "CVector.h"
#include "sdk/net/CNetServer.h"

#include <list>
#include <vector>

class CCheckpoint;
class CPacket;
class CPlayerManager;
class CVehicle;

// 84 bytes, position history used for respawning
struct SRespawnPosition
{
    CMatrix                     Matrix;
    CVector                     vecMoveSpeed;
    CVector                     vecTurnSpeed;
    unsigned short              usModel;
    CCheckpoint*                pCheckpoint;
    bool                        bGearDown;
    unsigned short              usAdjustableProperty;
};

class CPlayer
{
    friend class CPlayerManager;

public:
    enum eStatus
    {
        STATUS_CONNECTED,
        STATUS_CONNECTING,
        STATUS_JOINED,
    };

                            CPlayer                     ( CPlayerManager* pPlayerManager, const NetServerPlayerID& PlayerID );
                            ~CPlayer                    ( void );

    unsigned char           GetID                       ( void );
    unsigned long           GetConnectTime              ( void );

    const char*             GetNick                     ( void );
    void                    SetNick                     ( const char* szNick );

    unsigned long           GetVersion                  ( void )                                                    { return m_ulVersion; };
    void                    SetVersion                  ( unsigned long ulVersion );
    void                    SetBitStreamVersion         ( unsigned short usVersion );

    bool                    IsConnecting                ( void );
    bool                    IsJoined                    ( void );

    bool                    IsSpawned             ( void );
    void                    SetSpawned            ( bool bSpawned );

    void                    GetMatrix                   ( CMatrix& Matrix );
    void                    SetMatrix                   ( const CMatrix& Matrix );
    void                    GetPosition                 ( CVector& vecPosition );
    void                    GetMoveSpeed                ( CVector& vecMoveSpeed );
    void                    SetMoveSpeed                ( const CVector& vecMoveSpeed );
    void                    GetTurnSpeed                ( CVector& vecTurnSpeed );
    void                    SetTurnSpeed                ( const CVector& vecTurnSpeed );

    const CKeys&            GetKeys                     ( void );
    void                    SetKeys                     ( const CKeys& Keys );
    void                    SetLastKeys                 ( const CKeys& Keys );

    void                    SetDead                     ( bool bDead );

    const NetServerPlayerID& GetSocket                  ( void );
    char*                   GetSourceIP                 ( char* szBuffer );
    unsigned int            GetPing                     ( void );

    unsigned char           GetAdminLevel               ( void );
    void                    SetAdminLevel               ( unsigned char ucValue );
    unsigned char           GetLoginAttempts            ( void );
    void                    SetLoginAttempts            ( unsigned char ucValue );
    int                     GetNickChangeTime           ( void );
    void                    SetNickChangeTime           ( int iTime );
    unsigned long           GetVoteTime                 ( void );
    void                    SetVoteTime                 ( unsigned long ulTime );
    bool                    IsMuted                     ( void );
    void                    SetMuted                    ( bool bMuted );
    unsigned long           GetUnknownB8                ( void );
    void                    SetUnknownB8                ( unsigned long ulUnknown );
    unsigned long           GetUnknownBC                ( void );
    void                    SetUnknownBC                ( unsigned long ulUnknown );
    bool                    GetUnknownC0                ( void );
    void                    SetUnknownC0                ( bool bUnknown );

    CVehicle*               GetVehicle                  ( void );
    CVehicle*               SetVehicle                  ( CVehicle* pVehicle );
    void                    DestroyVehicle              ( void );

    float                   GetDistanceToCheckpoint     ( void );

    void                    Send                        ( const CPacket& Packet );
    static NetServerPacketReliability GetReliability    ( unsigned char ucFlags );

    std::vector < CAntiCheatCheck > ::iterator InfoBegin    ( void );
    std::vector < CAntiCheatCheck > ::iterator InfoEnd      ( void );
    void                    InfoAdd                     ( const CAntiCheatCheck& Info );
    void                    InfoClear                   ( void );

    bool                    GetRespawnPosition          ( SRespawnPosition& Position );

    unsigned long           GetRank                     ( void )                                                    { return m_ulRank; };
    void                    SetRank                     ( unsigned long ulRank )                                    { m_ulRank = ulRank; };

    int                     GetStatus                   ( void );
    void                    SetStatus                   ( int iStatus );

    bool                    IsDead                      ( void )                                                    { return m_bDead; };
    unsigned long           GetSyncCount                ( void )                                                    { return m_ulSyncCount; };
    void                    SetSyncCount                ( unsigned long ulCount )                                   { m_ulSyncCount = ulCount; };
    unsigned long           GetSyncTime                 ( void )                                                    { return m_ulSyncTime; };
    void                    SetSyncTime                 ( unsigned long ulTime )                                    { m_ulSyncTime = ulTime; };
    unsigned long           GetStateTime                ( void )                                                    { return m_ulStateTime; };

    void                    AddRespawnPosition          ( const SRespawnPosition& Position )                        { m_RespawnPositions.push_front ( Position ); };
    void                    ClearRespawnPositions       ( void )                                                    { m_RespawnPositions.clear (); };

    CCheckpoint*            GetCheckpoint               ( void )                                                    { return m_pCheckpoint; };
    void                    SetCheckpoint               ( CCheckpoint* pCheckpoint )                                { m_pCheckpoint = pCheckpoint; };
    CCheckpoint*            GetNextCheckpoint           ( void )                                                    { return m_pNextCheckpoint; };
    void                    SetNextCheckpoint           ( CCheckpoint* pCheckpoint )                                { m_pNextCheckpoint = pCheckpoint; };

    bool                    IsFinished                  ( void )                                                    { return m_bFinished; };
    void                    SetFinished                 ( bool bFinished )                                          { m_bFinished = bFinished; };
    unsigned long           GetFinishTime               ( void )                                                    { return m_ulFinishTime; };
    void                    SetFinishTime               ( unsigned long ulTime )                                    { m_ulFinishTime = ulTime; };

private:
    CPlayerManager*         m_pPlayerManager;
    unsigned char           m_ucID;
    char*                   m_szNick;
    unsigned long           m_ulVersion;
    unsigned short          m_usBitStreamVersion;
    int                     m_iStatus;
    bool                    m_bSpawned;
    CMatrix                 m_Matrix;
    CVector                 m_vecMoveSpeed;
    CVector                 m_vecTurnSpeed;
    CKeys                   m_Keys;
    CKeys                   m_LastKeys;
    float                   m_fHealth;
    bool                    m_bDead;
    unsigned char           m_ucAdminLevel;
    bool                    m_bMuted;
    unsigned long           m_ulConnectTime;
    unsigned long           m_ulStateTime;
    CVector                 m_vecStatePosition;
    CVehicle*               m_pVehicle;
    unsigned long           m_ulUnknownB8;
    unsigned long           m_ulUnknownBC;
    bool                    m_bUnknownC0;
    std::vector < CAntiCheatCheck > m_Info;
    NetServerPlayerID       m_PlayerID;
    std::list < SRespawnPosition > m_RespawnPositions;

public:
    bool                    m_bFirstRespawn;
    unsigned long           m_ulRespawnSpeedTime;
    CVector                 m_vecRespawnMoveSpeed;
    CVector                 m_vecRespawnTurnSpeed;

private:
    CCheckpoint*            m_pCheckpoint;
    CCheckpoint*            m_pNextCheckpoint;
    unsigned long           m_ulRank;
    bool                    m_bFinished;
    unsigned long           m_ulFinishTime;
    unsigned long           m_ulSyncCount;
    unsigned long           m_ulSyncTime;
    int                     m_iNickChangeTime;
    unsigned long           m_ulVoteTime;
    unsigned char           m_ucLoginAttempts;
};

#endif
